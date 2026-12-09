# Testes unitários — comunicação-base

Os testes desta etapa verificam a inicialização e o envio/recepção UART antes da implementação de sincronismo por botão, detecção de colisão e integridade. Não foram executados nesta versão; preencher os resultados somente após testar o firmware correspondente.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| RTOS | Zephyr |
| Interface | UART, 115200 baud, 8N1 |
| Ligação | TX de cada placa ao RX da outra; GND comum |
| Placa A | Ambiente PlatformIO `frdm_kl25z` |
| Placa B | Ambiente PlatformIO `frdm_kl25z_b` |
| Mensagem | `PLACA A: teste UART` ou `PLACA B: teste UART` |

O LED verde indica transmissão, o azul indica recepção e o vermelho pisca quando uma linha terminada em newline é recebida. O vermelho fica aceso se uma fila de comunicação encher.

## TU-BASE-01 — Estado inicial das placas

**Pré-condições:** Gravar o firmware A e B na placa correspondente.

**Etapas:**
1. Ligar as placas próximas uma da outra no tempo.
2. Observar os LEDs de estado logo após a inicialização.

**Resultado esperado:** A inicia transmitindo (verde); B inicia recebendo (azul).

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-BASE-02 — Transmissão e recepção de mensagem

**Pré-condições:** Placas conectadas por TX/RX e GND; A transmitindo e B recebendo.

**Etapas:**
1. Observar a placa A enviar mensagens durante seu período de transmissão.
2. Observar o LED vermelho da placa B.
3. Se houver analisador lógico ou adaptador UART disponível, conferir o texto recebido.

**Resultado esperado:** B recebe cada linha completa da placa A e sinaliza a recepção; a captura opcional mostra `PLACA A: teste UART`.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-BASE-03 — Alternância periódica de papéis

**Pré-condições:** As duas placas iniciam próximas uma da outra no tempo.

**Etapas:**
1. Observar os LEDs durante pelo menos 10 segundos.
2. Anotar o papel indicado em cada placa a cada 5 segundos.
3. Conferir a mensagem da placa que estiver transmitindo.

**Resultado esperado:** A alterna de TX para RX após aproximadamente 5 segundos; B alterna de RX para TX. Após aproximadamente 10 segundos, retornam aos papéis iniciais.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## Resultado

Registrar a versão do firmware, os resultados observados e eventuais falhas. Não considerar vídeos de versões anteriores como evidência desta etapa.
