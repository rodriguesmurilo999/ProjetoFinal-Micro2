# Testes de sistema — comunicação-base

Verificar o funcionamento conjunto das duas placas antes da inclusão de sincronismo por botão, detecção de colisão e integridade. Os resultados devem ser preenchidos após executar esta versão; os vídeos existentes foram gravados com uma implementação anterior e não são evidência destes testes.

## Condições

| Item | Configuração |
|---|---|
| Placas | 2 × FRDM-KL25Z |
| Firmware | A em `frdm_kl25z`; B em `frdm_kl25z_b` |
| Ligações | TX-A → RX-B, TX-B → RX-A e GND comum |
| Inicialização | Ligar as placas próximas uma da outra no tempo |

## TS-BASE-01 — Comunicação nos dois sentidos

**Pré-condições:** Firmware desta etapa gravado nas duas placas e ligações conferidas.

**Etapas:**
1. Ligar as placas próximas uma da outra no tempo.
2. Durante os primeiros 5 segundos, observar A transmitindo e B recebendo.
3. Durante os 5 segundos seguintes, observar B transmitindo e A recebendo.
4. Repetir o ciclo.

**Resultado esperado:** As mensagens chegam à placa em recepção, indicada por um breve piscar do LED vermelho; os LEDs verde e azul indicam os papéis atuais.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## TS-BASE-02 — Repetição de ciclos

**Pré-condições:** TS-BASE-01 concluído sem falhas de ligação.

**Etapas:**
1. Manter as placas ligadas por pelo menos um minuto.
2. Observar seis ou mais alternâncias de papel.
3. Registrar qualquer perda de indicação, travamento ou divergência entre as placas.

**Resultado esperado:** A troca TX/RX continua ocorrendo aproximadamente a cada 5 segundos e as mensagens continuam sendo recebidas nos períodos correspondentes.

| Resultado observado | Situação | Evidência | Observações |
|---|---|---|---|
|  | Não executado |  |  |

## Registro

Para cada execução, anotar a versão do firmware, o resultado, eventuais falhas e o caminho da evidência salva nesta pasta. Esta etapa não testa sincronismo por botão, colisão, recuperação de colisão ou integridade de conteúdo.
