# Testes unitários — integridade de mensagens

Testes para os quadros com tamanho e checksum, mantendo os testes de sincronismo e colisão das etapas anteriores. Os resultados ainda não foram medidos.

## Formato do quadro

`[0x7E][tamanho][payload][checksum]`

O checksum é o XOR do byte de tamanho com todos os bytes do payload. Por exemplo, para o payload `A`: `0x7E 0x01 0x41 0x40`.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Interface | UART, 115200 baud, 8N1 |
| Ligação | TX de cada placa ao RX da outra; GND comum |
| Botão | PTB0 com pull-up interno; pressionado conecta o pino ao GND |
| Firmware A | PlatformIO `frdm_kl25z` |
| Firmware B | PlatformIO `frdm_kl25z_b` |

O LED vermelho pisca brevemente para um quadro íntegro. Um quadro com checksum inválido ou incompleto mantém o LED vermelho aceso por mais tempo. Colisão continua indicada por LED vermelho constante, com LEDs verde e azul apagados.

## TU-INT-01 — Receber quadro íntegro

**Pré-condições:** Placa receptora no modo RX, sem colisão; UART de teste configurada para 115200 baud, 8N1.

**Etapas:**
1. Enviar `0x7E 0x01 0x41 0x40` para a UART da placa.
2. Observar o LED vermelho.

**Resultado esperado:** O quadro é aceito e o LED vermelho pisca brevemente.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-INT-02 — Detectar checksum inválido

**Pré-condições:** Placa receptora no modo RX.

**Etapas:**
1. Enviar `0x7E 0x01 0x41 0x41` (checksum incorreto para o payload `A`).
2. Observar o LED vermelho.

**Resultado esperado:** O quadro é rejeitado e o LED vermelho permanece aceso por mais tempo do que no teste de quadro íntegro.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-INT-03 — Detectar quadro incompleto

**Pré-condições:** Placa receptora no modo RX.

**Etapas:**
1. Enviar `0x7E 0x03 0x41` sem completar o payload nem enviar checksum.
2. Aguardar pelo menos 250 ms e observar o LED vermelho.

**Resultado esperado:** O receptor descarta o quadro incompleto após o timeout e sinaliza falha de integridade com um pulso vermelho mais longo.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-INT-04 — Bytes de sincronismo dentro do payload

**Pré-condições:** Placa receptora no modo RX, sem colisão.

**Etapas:**
1. Enviar `0x7E 0x02 0xF1 0xF2 0x01`. O payload contém os dois bytes reservados para sincronismo; o checksum XOR esperado é `0x01`.
2. Observar o LED vermelho e confirmar que os papéis das placas não mudaram.

**Resultado esperado:** O quadro é aceito como íntegro. Os bytes `0xF1` e `0xF2` são tratados como payload, não como comandos de sincronismo.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## TU-INT-05 — Regressão de sincronismo e colisão

**Pré-condições:** Firmwares desta etapa gravados nas duas placas.

**Etapas:**
1. Sincronizar as placas pressionando cada botão em execuções separadas.
2. Confirmar recepção de mensagens íntegras nos dois sentidos.
3. Provocar uma colisão conforme o teste de sistema e depois sincronizar novamente.

**Resultado esperado:** O sincronismo e a detecção/recuperação de colisão continuam funcionando, e os quadros íntegros voltam a ser recebidos após a sincronização.

| Resultado observado | Situação | Evidência |
|---|---|---|
|  | Não executado |  |

## Resultado

Registrar versão do firmware, resultados observados e caminhos das evidências. Não considerar os resultados acima aprovados antes da execução.
