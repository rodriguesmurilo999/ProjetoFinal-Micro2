#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>

#define PLACA_A 1
#define PLACA_B 2

#ifndef IDENTIFICACAO_PLACA
#define IDENTIFICACAO_PLACA PLACA_A
#endif

#if IDENTIFICACAO_PLACA != PLACA_A && IDENTIFICACAO_PLACA != PLACA_B
#error "IDENTIFICACAO_PLACA deve ser PLACA_A ou PLACA_B"
#endif

#define LED_RX_NODE DT_ALIAS(led0)
#define LED_TX_NODE DT_ALIAS(led1)
#define LED_ATIVIDADE_NODE DT_ALIAS(led2)
#define UART_DEVICE_NODE DT_CHOSEN(zephyr_console)
#define GPIO_BOTAO_NODE DT_NODELABEL(gpiob)

#define PERIODO_MODO_MS 5000
#define INTERVALO_ENVIO_MS 1000
#define TEMPO_CANAL_LIVRE_MS 50
#define DEBOUNCE_BOTAO_MS 30
#define PIN_BOTAO 0
#define CMD_TX_PLACA_A 0xF1
#define CMD_TX_PLACA_B 0xF2
#define INICIO_PACOTE 0x7E
#define MAX_PAYLOAD 32
#define TIMEOUT_PACOTE_RX_MS 250

typedef enum {
    RX_ESPERANDO_INICIO,
    RX_LENDO_TAMANHO,
    RX_LENDO_PAYLOAD,
    RX_LENDO_CHECKSUM
} estado_rx_t;

static const struct gpio_dt_spec led_rx =
    GPIO_DT_SPEC_GET(LED_RX_NODE, gpios);
static const struct gpio_dt_spec led_tx =
    GPIO_DT_SPEC_GET(LED_TX_NODE, gpios);
static const struct gpio_dt_spec led_atividade =
    GPIO_DT_SPEC_GET(LED_ATIVIDADE_NODE, gpios);
static const struct device *const uart_dev =
    DEVICE_DT_GET(UART_DEVICE_NODE);
static const struct device *const gpio_b =
    DEVICE_DT_GET(GPIO_BOTAO_NODE);

K_MSGQ_DEFINE(tx_queue, sizeof(uint8_t), 64, 1);
K_MSGQ_DEFINE(rx_queue, sizeof(uint8_t), 64, 1);

static volatile bool erro_sistema;
static volatile bool colisao_detectada;
static volatile bool sincronismo_pendente;
static bool colisao;
static uint8_t tx_byte;
static volatile bool tx_byte_pendente;
static uint32_t inicio_modo;
static uint32_t proximo_envio;
static volatile uint32_t ultimo_byte_rx;
static estado_rx_t estado_rx = RX_ESPERANDO_INICIO;
static uint8_t rx_tamanho;
static uint8_t rx_indice;
static uint8_t rx_checksum;
static uint32_t ultimo_byte_pacote;
static bool led_atividade_aceso;
static uint32_t led_atividade_ate;
static volatile bool modo_tx =
#if IDENTIFICACAO_PLACA == PLACA_A
    true;
#else
    false;
#endif

#if IDENTIFICACAO_PLACA == PLACA_A
static const uint8_t mensagem[] = "PLACA A: teste UART\r\n";
#else
static const uint8_t mensagem[] = "PLACA B: teste UART\r\n";
#endif

static void atualizar_leds_modo(void)
{
    gpio_pin_set_dt(&led_tx, !colisao && modo_tx);
    gpio_pin_set_dt(&led_rx, !colisao && !modo_tx);
}

static void resetar_receptor_pacote(void)
{
    estado_rx = RX_ESPERANDO_INICIO;
    rx_tamanho = 0;
    rx_indice = 0;
    rx_checksum = 0;
}

static void sinalizar_integridade(bool valido, uint32_t agora)
{
    led_atividade_aceso = true;
    led_atividade_ate = agora + (valido ? 150 : 600);
}

static uint8_t calcular_checksum(uint8_t tamanho, const uint8_t *dados)
{
    uint8_t checksum = tamanho;

    for (uint8_t i = 0; i < tamanho; i++) {
        checksum ^= dados[i];
    }

    return checksum;
}

static bool eh_comando_sincronismo(uint8_t byte)
{
    return byte == CMD_TX_PLACA_A || byte == CMD_TX_PLACA_B;
}

static void definir_transmissor(uint8_t placa_tx, uint32_t agora)
{
    bool estava_em_colisao = colisao;

    colisao = false;
    colisao_detectada = false;
    sincronismo_pendente = false;
    modo_tx = (placa_tx == IDENTIFICACAO_PLACA);
    inicio_modo = agora;
    proximo_envio = agora;
    resetar_receptor_pacote();
    atualizar_leds_modo();

    if (estava_em_colisao && !erro_sistema) {
        gpio_pin_set_dt(&led_atividade, 0);
    }
}

static int enfileirar_mensagem(void)
{
    uint8_t tamanho = (uint8_t)(sizeof(mensagem) - 1);
    uint8_t pacote[MAX_PAYLOAD + 3];

    if (tamanho == 0 || tamanho > MAX_PAYLOAD) {
        erro_sistema = true;
        return -EINVAL;
    }

    if (colisao || colisao_detectada) {
        return -EBUSY;
    }

    pacote[0] = INICIO_PACOTE;
    pacote[1] = tamanho;
    for (uint8_t i = 0; i < tamanho; i++) {
        pacote[i + 2] = mensagem[i];
    }
    pacote[tamanho + 2] = calcular_checksum(tamanho, &pacote[2]);

    for (size_t i = 0; i < (size_t)tamanho + 3; i++) {
        if (colisao || colisao_detectada) {
            return -EBUSY;
        }

        if (k_msgq_put(&tx_queue, &pacote[i], K_NO_WAIT) != 0) {
            erro_sistema = true;
            return -ENOSPC;
        }
    }

    if (colisao || colisao_detectada) {
        return -EBUSY;
    }

    uart_irq_tx_enable(uart_dev);
    return 0;
}

static int solicitar_sincronismo(uint32_t agora)
{
    uint8_t comando =
#if IDENTIFICACAO_PLACA == PLACA_A
        CMD_TX_PLACA_A;
#else
        CMD_TX_PLACA_B;
#endif

    if (k_msgq_put(&tx_queue, &comando, K_NO_WAIT) != 0) {
        erro_sistema = true;
        return -ENOSPC;
    }

    definir_transmissor(IDENTIFICACAO_PLACA, agora);
    uart_irq_tx_enable(uart_dev);
    return 0;
}

static void entrar_em_colisao(void)
{
    if (colisao) {
        return;
    }

    colisao = true;
    colisao_detectada = false;
    sincronismo_pendente = false;
    uart_irq_tx_disable(uart_dev);
    k_msgq_purge(&tx_queue);
    tx_byte_pendente = false;
    atualizar_leds_modo();
}

static void processar_byte_rx(uint8_t byte, uint32_t agora)
{
    if (byte == CMD_TX_PLACA_A || byte == CMD_TX_PLACA_B) {
        uart_irq_tx_disable(uart_dev);
        k_msgq_purge(&tx_queue);
        tx_byte_pendente = false;
        definir_transmissor(byte == CMD_TX_PLACA_A ? PLACA_A : PLACA_B,
                            agora);
        return;
    }

    if (modo_tx) {
        resetar_receptor_pacote();
        entrar_em_colisao();
        return;
    }

    if (colisao) {
        return;
    }

    if (estado_rx == RX_ESPERANDO_INICIO) {
        if (byte == INICIO_PACOTE) {
            estado_rx = RX_LENDO_TAMANHO;
            ultimo_byte_pacote = agora;
        }
        return;
    }

    if (byte == INICIO_PACOTE) {
        estado_rx = RX_LENDO_TAMANHO;
        rx_tamanho = 0;
        rx_indice = 0;
        rx_checksum = 0;
        ultimo_byte_pacote = agora;
        return;
    }

    ultimo_byte_pacote = agora;

    switch (estado_rx) {
        case RX_LENDO_TAMANHO:
            if (byte == 0 || byte > MAX_PAYLOAD) {
                resetar_receptor_pacote();
                sinalizar_integridade(false, agora);
            } else {
                rx_tamanho = byte;
                rx_indice = 0;
                rx_checksum = byte;
                estado_rx = RX_LENDO_PAYLOAD;
            }
            break;

        case RX_LENDO_PAYLOAD:
            rx_indice++;
            rx_checksum ^= byte;
            if (rx_indice >= rx_tamanho) {
                estado_rx = RX_LENDO_CHECKSUM;
            }
            break;

        case RX_LENDO_CHECKSUM:
            if (byte == rx_checkum) {
                sinalizar_integridade(true, agora);
                resetar_receptor_pacote();
                return;
            else {
                sinalizar_integridade(false, agora);
                resetar_receptor_pacote();
                return;
            }

        default:
            resetar_receptor_pacote();
            break;
    }
}

static void verificar_timeout_pacote(uint32_t agora)
{
    if (estado_rx == RX_ESPERANDO_INICIO) {
        return;
    }

    if ((uint32_t)(agora - ultimo_byte_pacote) >=
        TIMEOUT_PACOTE_RX_MS) {
        resetar_receptor_pacote();
        sinalizar_integridade(false, agora);
    }
}

static void uart_isr_callback(const struct device *dev, void *user_data)
{
    uint8_t byte;

    ARG_UNUSED(user_data);

    if (!uart_irq_update(dev)) {
        return;
    }

    if (uart_irq_rx_ready(dev)) {
        while (uart_fifo_read(dev, &byte, 1) == 1) {
            ultimo_byte_rx = k_uptime_get_32();

            if (eh_comando_sincronismo(byte)) {
                sincronismo_pendente = true;
                uart_irq_tx_disable(dev);
            } else if (modo_tx && !sincronismo_pendente) {
                colisao_detectada = true;
                tx_byte_pendente = false;
                uart_irq_tx_disable(dev);
            }

            if (k_msgq_put(&rx_queue, &byte, K_NO_WAIT) != 0) {
                erro_sistema = true;
            }
        }
    }

    if (colisao_detectada || sincronismo_pendente) {
        uart_irq_tx_disable(dev);
    } else if (uart_irq_tx_ready(dev)) {
        while (uart_irq_tx_ready(dev)) {
            if (colisao_detectada || sincronismo_pendente) {
                uart_irq_tx_disable(dev);
                break;
            }

            if (!tx_byte_pendente) {
                if (k_msgq_get(&tx_queue, &tx_byte, K_NO_WAIT) != 0) {
                    uart_irq_tx_disable(dev);
                    break;
                }
                tx_byte_pendente = true;
            }

            if (uart_fifo_fill(dev, &tx_byte, 1) == 1) {
                tx_byte_pendente = false;
            } else {
                break;
            }
        }
    }
}

int main(void)
{
    int rc;

    if (!gpio_is_ready_dt(&led_rx) ||
        !gpio_is_ready_dt(&led_tx) ||
        !gpio_is_ready_dt(&led_atividade) ||
        !device_is_ready(uart_dev) ||
        !device_is_ready(gpio_b)) {
        return -ENODEV;
    }

    rc = gpio_pin_configure_dt(&led_rx, GPIO_OUTPUT_INACTIVE);
    if (rc < 0) {
        return rc;
    }
    rc = gpio_pin_configure_dt(&led_tx, GPIO_OUTPUT_INACTIVE);
    if (rc < 0) {
        return rc;
    }
    rc = gpio_pin_configure_dt(&led_atividade, GPIO_OUTPUT_INACTIVE);
    if (rc < 0) {
        return rc;
    }
    rc = gpio_pin_configure(gpio_b, PIN_BOTAO,
                            GPIO_INPUT | GPIO_PULL_UP);
    if (rc < 0) {
        return rc;
    }

    rc = uart_irq_callback_user_data_set(uart_dev, uart_isr_callback, NULL);
    if (rc < 0) {
        return rc;
    }

    atualizar_leds_modo();
    uart_irq_rx_enable(uart_dev);

    inicio_modo = k_uptime_get_32();
    proximo_envio = inicio_modo;
    ultimo_byte_rx = inicio_modo;
    int botao_estado_lido = gpio_pin_get(gpio_b, PIN_BOTAO);
    if (botao_estado_lido < 0) {
        return botao_estado_lido;
    }
    int botao_estado_estavel = botao_estado_lido;
    uint32_t botao_mudou_em = inicio_modo;

    while (1) {
        uint32_t agora = k_uptime_get_32();
        uint8_t byte;

        if (colisao_detectada) {
            entrar_em_colisao();
        }

        while (k_msgq_get(&rx_queue, &byte, K_NO_WAIT) == 0) {
            processar_byte_rx(byte, agora);
        }
        verificar_timeout_pacote(agora);

        int botao_estado_atual = gpio_pin_get(gpio_b, PIN_BOTAO);
        if (botao_estado_atual < 0) {
            erro_sistema = true;
        } else {
            if (botao_estado_atual != botao_estado_lido) {
                botao_estado_lido = botao_estado_atual;
                botao_mudou_em = agora;
            }

            if (botao_estado_lido != botao_estado_estavel &&
                (uint32_t)(agora - botao_mudou_em) >=
                    DEBOUNCE_BOTAO_MS) {
                botao_estado_estavel = botao_estado_lido;
                if (botao_estado_estavel == 0) {
                    solicitar_sincronismo(agora);
                }
            }
        }

        if (!colisao &&
            (uint32_t)(agora - inicio_modo) >= PERIODO_MODO_MS) {
            inicio_modo = agora;
            modo_tx = !modo_tx;
            proximo_envio = agora;
            atualizar_leds_modo();
        }

        if (led_atividade_aceso &&
            (int32_t)(agora - led_atividade_ate) >= 0) {
            led_atividade_aceso = false;
            gpio_pin_set_dt(&led_atividade, 0);
        }

        gpio_pin_set_dt(&led_atividade,
                        erro_sistema || colisao || led_atividade_aceso);

        if (!erro_sistema && !colisao && !colisao_detectada && modo_tx &&
            (int32_t)(agora - ultimo_byte_rx) >= TEMPO_CANAL_LIVRE_MS &&
            (int32_t)(agora - proximo_envio) >= 0) {
            int rc_envio = enfileirar_mensagem();
            if (rc_envio == 0) {
                proximo_envio = agora + INTERVALO_ENVIO_MS;
            } else if (rc_envio == -EBUSY) {
                entrar_em_colisao();
            }
        }

        k_msleep(10);
    }

    return 0;
}
