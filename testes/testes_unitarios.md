# Testes unitários — sincronismo por botão

Estes testes verificam o botão, a mensagem de sincronismo e os estados das placas. Executar nos firmwares desta etapa; os resultados abaixo ainda não foram medidos.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Interface | UART, 115200 baud, 8N1 |
| Ligação | TX de cada placa ao RX da outra; GND comum |
| Botão | PTB0 com pull-up interno; pressionado conecta o pino ao GND |
| Firmware A | PlatformIO `frdm_kl25z` |
| Firmware B | PlatformIO `frdm_kl25z_b` |

O LED verde indica transmissão, o azul indica recepção e o vermelho pisca ao receber uma linha completa. O vermelho permanece aceso se ocorrer erro de fila ou leitura do botão.

## TU-SYNC-01 — Inicialização e comunicação-base

**Pré-condições:** Firmware A e B gravados e a ligação UART conferida.

**Etapas:**
1. Ligar as placas próximas uma da outra no tempo.
2. Observar os LEDs e as mensagens durante os primeiros 5 segundos.

**Resultado esperado:** A inicia transmitindo e B recebendo; B sinaliza as linhas completas recebidas.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-SYNC-02 — Sincronizar pela placa A

**Pré-condições:** As placas estão em comunicação e A está no modo de recepção (após a primeira alternância).

**Etapas:**
1. Pressionar e soltar o botão conectado ao PTB0 da placa A.
2. Observar os LEDs das duas placas e as mensagens recebidas.

**Resultado esperado:** A passa a transmitir e B a receber; B pisca o LED vermelho ao receber uma linha completa.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-SYNC-03 — Sincronizar pela placa B

**Pré-condições:** As placas estão em comunicação e B está no modo de recepção.

**Etapas:**
1. Pressionar e soltar o botão conectado ao PTB0 da placa B.
2. Observar os LEDs das duas placas e as mensagens recebidas.

**Resultado esperado:** B passa a transmitir e A a receber; A pisca o LED vermelho ao receber uma linha completa.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-SYNC-04 — Debounce e ciclo após sincronização

**Pré-condições:** As duas placas estão ligadas e em comunicação.

**Etapas:**
1. Fazer um único pressionamento e soltura do botão.
2. Observar os estados por pelo menos 6 segundos.

**Resultado esperado:** Um pressionamento gera uma sincronização, sem alternâncias repetidas por bounce; após aproximadamente 5 segundos os papéis alternam automaticamente.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## Resultado

Registrar a versão do firmware, o resultado observado e a evidência capturada. Esta etapa ainda não testa detecção de colisão ou verificação de integridade.
