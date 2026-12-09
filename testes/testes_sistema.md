# Testes de sistema — sincronismo por botão

Verificar o sincronismo entre as duas placas, a comunicação após a sincronização e a regressão da alternância periódica. Preencher os resultados somente após executar esta versão.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Firmware | A em `frdm_kl25z`; B em `frdm_kl25z_b` |
| Ligações | TX-A → RX-B, TX-B → RX-A e GND comum |
| Botões | PTB0 de cada placa ligado ao GND quando pressionado |

## TS-SYNC-01 — Sincronização acionada em cada placa

**Pré-condições:** Firmware desta etapa gravado nas duas placas; UART e botões conectados.

**Etapas:**
1. Iniciar as duas placas e aguardar a primeira alternância de 5 segundos.
2. Pressionar o botão da placa A; observar os papéis e a recepção de mensagens.
3. Após alguns ciclos, pressionar o botão da placa B; observar novamente.

**Resultado esperado:** Ao pressionar A, A transmite e B recebe. Ao pressionar B, B transmite e A recebe. O receptor pisca o LED vermelho ao receber uma linha completa.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## TS-SYNC-02 — Regressão da alternância periódica

**Pré-condições:** TS-SYNC-01 executado.

**Etapas:**
1. Pressionar um dos botões para iniciar a sincronização.
2. Não pressionar botões durante pelo menos 15 segundos.
3. Observar três mudanças de papel e as mensagens recebidas em cada período.

**Resultado esperado:** As placas mantêm papéis opostos e alternam aproximadamente a cada 5 segundos após a sincronização.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## Registro

Anotar a versão do firmware, o resultado de cada teste, falhas observadas e os caminhos das evidências salvas nesta pasta. Esta etapa não testa colisão nem integridade.
