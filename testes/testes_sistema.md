# Testes de sistema — sincronismo e detecção de colisão

Verificar a detecção de transmissão simultânea, a indicação visual e a recuperação pelo botão, além dos testes de regressão das etapas anteriores. Preencher os resultados somente após a execução desta versão.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Firmware | A em `frdm_kl25z`; B em `frdm_kl25z_b` |
| Ligações | TX-A → RX-B, TX-B → RX-A e GND comum |
| Botões | PTB0 de cada placa ligado ao GND quando pressionado |

## TS-COL-01 — Detectar e sinalizar colisão

**Pré-condições:** Firmware desta etapa gravado nas duas placas e ligações conferidas.

**Etapas:**
1. Ligar a placa A e aguardar aproximadamente 5 segundos.
2. Ligar a placa B.
3. Aguardar aproximadamente 5 segundos e observar o comportamento de ambas.

**Resultado esperado:** Quando ambas tentam transmitir, detectam dados recebidos enquanto estão em TX, interrompem as mensagens pendentes, apagam os LEDs verde/azul e mantêm o LED vermelho aceso.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## TS-COL-02 — Recuperação e regressão por botão

**Pré-condições:** TS-COL-01 deixou as placas em colisão.

**Etapas:**
1. Pressionar o botão de uma das placas.
2. Confirmar que os papéis de TX e RX ficam opostos e que as mensagens voltam a ser recebidas.
3. Aguardar pelo menos dois ciclos de 5 segundos.

**Resultado esperado:** O botão reestabelece a transmissão e recepção, apaga a indicação de colisão e mantém o sincronismo e a comunicação-base durante os ciclos seguintes.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## Registro

Anotar a versão do firmware, resultados, falhas e caminhos das evidências. Esta etapa não testa integridade de conteúdo.
