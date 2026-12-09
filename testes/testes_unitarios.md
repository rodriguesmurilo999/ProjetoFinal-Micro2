# Testes unitários — sincronismo e detecção de colisão

Testes para a implementação integrada das funcionalidades anteriores com detecção de transmissão simultânea. Os resultados ainda não foram medidos.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Interface | UART, 115200 baud, 8N1 |
| Ligação | TX de cada placa ao RX da outra; GND comum |
| Botão | PTB0 com pull-up interno; pressionado conecta o pino ao GND |
| Firmware A | PlatformIO `frdm_kl25z` |
| Firmware B | PlatformIO `frdm_kl25z_b` |

O LED verde indica transmissão, o azul recepção e o vermelho uma linha completa recebida. Em colisão, o vermelho permanece aceso e os LEDs verde/azul apagam. Uma nova pressão de botão sincroniza os papéis e limpa a indicação de colisão.

## TU-COL-01 — Detectar transmissão simultânea

**Pré-condições:** Firmware desta etapa gravado nas duas placas; TX/RX e GND conectados.

**Etapas:**
1. Ligar a placa A.
2. Aguardar aproximadamente 5 segundos e ligar a placa B.
3. Após mais aproximadamente 5 segundos, observar os LEDs e as mensagens.

**Resultado esperado:** As placas entram em transmissão ao mesmo tempo, recebem dados uma da outra, interrompem as mensagens pendentes e indicam colisão com LED vermelho aceso e LEDs verde/azul apagados.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-COL-02 — Sair da colisão com o botão

**Pré-condições:** TU-COL-01 deixou as placas no estado de colisão.

**Etapas:**
1. Pressionar o botão PTB0 de apenas uma das placas.
2. Observar os LEDs e as mensagens recebidas.

**Resultado esperado:** A placa cujo botão foi pressionado passa a transmitir; a outra passa a receber. O LED vermelho de colisão apaga e o receptor sinaliza as linhas completas recebidas.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-COL-03 — Regressão do sincronismo e da comunicação-base

**Pré-condições:** As placas estão fora do estado de colisão e conectadas.

**Etapas:**
1. Pressionar o botão da placa A e depois o da placa B em testes separados.
2. Observar os LEDs, as mensagens e as alternâncias de 5 segundos.

**Resultado esperado:** Cada botão sincroniza a placa correspondente como transmissora e a outra como receptora; as mensagens e a alternância periódica continuam funcionando sem indicação falsa de colisão.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## Resultado

Registrar versão do firmware, resultados observados e caminhos das evidências. Esta etapa ainda não testa verificação de integridade.
