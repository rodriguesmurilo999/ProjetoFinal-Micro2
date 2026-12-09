# Testes de sistema — verificação de integridade

Verificar quadros íntegros e inválidos no sistema integrado, além da regressão de sincronismo e detecção de colisão. Os resultados ainda não foram medidos.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Firmware | A em `frdm_kl25z`; B em `frdm_kl25z_b` |
| Ligações | TX-A → RX-B, TX-B → RX-A e GND comum |
| Botões | PTB0 de cada placa ligado ao GND quando pressionado |
| UART de teste | 115200 baud, 8N1, nível lógico compatível com a placa |

## TS-INT-01 — Comunicação normal com integridade

**Pré-condições:** Firmware desta etapa gravado e sincronismo estabelecido.

**Etapas:**
1. Permitir que as placas troquem mensagens nos dois sentidos.
2. Observar o LED vermelho da placa receptora.
3. Repetir por pelo menos cinco mensagens em cada direção.

**Resultado esperado:** Mensagens completas passam pela verificação e são sinalizadas com um pulso vermelho breve.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## TS-INT-02 — Rejeitar dados alterados ou incompletos

**Pré-condições:** Placa receptora no modo RX e acesso a uma fonte UART de teste.

**Etapas:**
1. Enviar um quadro com payload alterado sem atualizar o checksum.
2. Enviar um quadro incompleto e aguardar o timeout de recepção.
3. Observar a indicação do LED vermelho.

**Resultado esperado:** Os dois quadros são rejeitados e sinalizados por um pulso vermelho mais longo; nenhum é tratado como mensagem íntegra.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## TS-INT-03 — Regressão das etapas anteriores

**Pré-condições:** TS-INT-01 executado.

**Etapas:**
1. Sincronizar as placas com o botão e confirmar a troca de TX/RX.
2. Provocar colisão usando o procedimento já definido e observar a indicação.
3. Recuperar pelo botão e repetir a troca de mensagens.

**Resultado esperado:** Sincronismo e detecção/recuperação de colisão continuam funcionando; após a recuperação, mensagens íntegras voltam a ser aceitas.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## Registro

Anotar a versão do firmware, resultados, falhas e caminhos das evidências. Não registrar como aprovado nenhum teste que ainda não foi executado.
