# PSI-Microcontroladores2-Aula12
Atividade: Sincronismo, Detecção de Colisão e Integridade

## Introdução

Na atividade anterior, vocês desenvolveram um código de comunicação serial que utiliza filas e interrupção para operar em dois modos: recepção por 5 segundos e transmissão por 5 segundos.

Nesta atividade, o objetivo é realizar em duplas a comunicação entre duas placas e refinar o protocolo de comunicação com sincronismo, detecção de colisão e verificação de integridade.

_Lembrete_: o código-base para a atividade anterior está disponível em: https://github.com/zephyrproject-rtos/zephyr/tree/main/samples/drivers/uart/echo_bot

## Implementação atual — sincronismo, colisão e integridade

Esta versão integra a comunicação UART-base, o sincronismo por botão, a detecção de colisão e a verificação de integridade:

- A placa A inicia transmitindo e a placa B inicia recebendo.
- Pressionar o botão da placa A sincroniza A como transmissora e B como receptora; pressionar o botão da placa B faz o inverso.
- O botão usa PTB0 com pull-up interno e debounce por software.
- Depois da sincronização, os papéis continuam alternando a cada 5 segundos.
- A placa transmissora envia uma mensagem de teste por quadro UART, uma vez por segundo. O quadro contém marcador `0x7E`, tamanho, payload e checksum XOR do tamanho com o payload.
- A receptora valida o tamanho, o checksum e o tempo de recepção; quadros incompletos expiram após 250 ms.
- Antes de cada mensagem, o firmware aguarda 50 ms sem receber bytes. Dados recebidos enquanto a placa está em TX provocam estado de colisão.
- O LED verde indica transmissão, o azul indica recepção e o vermelho pisca brevemente para um quadro íntegro ou por mais tempo para um quadro inválido/incompleto.
- Se a placa estiver no modo de transmissão e receber dados da outra placa, interrompe as mensagens pendentes e sinaliza colisão: LED vermelho aceso e LEDs verde/azul apagados.
- A colisão fica indicada até uma nova sincronização por botão. O botão também restabelece a transmissão e recepção em papéis opostos.

Compile e grave cada placa com a identificação correspondente:

```text
pio run -e frdm_kl25z
pio run -e frdm_kl25z_b
```

O ambiente `frdm_kl25z` gera o firmware da placa A; `frdm_kl25z_b`, o da placa B. Conecte TX de cada placa ao RX da outra e una os GNDs. Para testar colisão, inicie a placa B aproximadamente 5 segundos depois da placa A; para sair do estado de colisão, pressione o botão de uma das placas. Os testes desta etapa estão em [testes/testes_unitarios.md](testes/testes_unitarios.md) e [testes/testes_sistema.md](testes/testes_sistema.md); a saída esperada está em [testes/evidencias/evidencia4.txt](testes/evidencias/evidencia4.txt).

## Etapa 5: Validação final e evidências

Esta etapa não adiciona um novo recurso ao firmware. Ela consolida a modelagem e verifica o funcionamento integrado dos três requisitos da atividade. Os diagramas abaixo representam a evolução dos estados; os roteiros de teste estão em [testes/testes_unitarios.md](testes/testes_unitarios.md) e [testes/testes_sistema.md](testes/testes_sistema.md).

### Diagrama de estados — versão 1: sincronismo

```mermaid
stateDiagram-v2
    [*] --> A_TX_B_RX
    A_TX_B_RX --> B_TX_A_RX: 5 s ou botão da placa B
    B_TX_A_RX --> A_TX_B_RX: 5 s ou botão da placa A
```

### Diagrama de estados — versão 2: sincronismo e colisão

```mermaid
stateDiagram-v2
    [*] --> A_TX_B_RX
    A_TX_B_RX --> B_TX_A_RX: 5 s ou botão da placa B
    B_TX_A_RX --> A_TX_B_RX: 5 s ou botão da placa A
    A_TX_B_RX --> COLISAO: A recebe dados enquanto transmite
    B_TX_A_RX --> COLISAO: B recebe dados enquanto transmite
    COLISAO --> A_TX_B_RX: botão da placa A
    COLISAO --> B_TX_A_RX: botão da placa B
```

### Diagrama de estados — versão 3: integridade

```mermaid
stateDiagram-v2
    [*] --> A_TX_B_RX
    A_TX_B_RX --> B_TX_A_RX: 5 s ou botão da placa B
    B_TX_A_RX --> A_TX_B_RX: 5 s ou botão da placa A
    A_TX_B_RX --> COLISAO: A recebe dados enquanto transmite
    B_TX_A_RX --> COLISAO: B recebe dados enquanto transmite
    COLISAO --> A_TX_B_RX: botão da placa A
    COLISAO --> B_TX_A_RX: botão da placa B
    A_TX_B_RX --> A_TX_B_RX: B valida quadro / pulso vermelho breve
    A_TX_B_RX --> A_TX_B_RX: B rejeita quadro / pulso vermelho longo
    B_TX_A_RX --> B_TX_A_RX: A valida quadro / pulso vermelho breve
    B_TX_A_RX --> B_TX_A_RX: A rejeita quadro / pulso vermelho longo
```

Na versão 3, a placa receptora valida o marcador, o tamanho, o payload e o checksum XOR; se o quadro não terminar dentro do timeout, ele é rejeitado. Os bytes `0xF1` e `0xF2` só são comandos de sincronismo quando recebidos fora de um quadro.

**Status da validação:** os roteiros estão preparados, mas os testes de hardware ainda precisam ser executados e registrados. Os arquivos `evidencia*.txt` em `testes/evidencias` descrevem saídas esperadas; não são evidências de execução. Após os testes, salvar fotos ou capturas reais em `results/` e descrever/linkar cada uma aqui, como exige a atividade. Não marcar os testes como aprovados antes da execução.

## Etapa 1: Modelagem e Planejamento de Testes

Considerando o cenário proposto de comunicação entre duas placas com modo de operação simples de 5 segundos para transmitir e 5 segundos para receber, é natural que ocorram problemas de sincronismo: uma placa pode acabar transmitindo enquanto a outra está transmitindo também, e mesmo no recebimento podemos não receber a mensagem completa.

### 1.1. Sincronismo por Botão

A proposta é elaborar um sincronismo entre as duas placas por meio de um botão, de forma similar ao realizado na atividade de semáforos de pedestres e veículos. Dica: provavelmente os códigos não serão os mesmos, ou algum ajuste adaptativo deve ser realizado para que uma placa esteja no modo de transmissão após o usuário apertar o botão, e a outra placa esteja no modo de recepção.

_Elabore um diagrama de transição de estados inicial para modelar como as duas placas irão interagir com o sincronismo por botão, considerando os diversos estados possíveis e os eventos que determinam as transições de estados (vocês podem utilizar o D2 diagrams visto em atividade anterior: https://play.d2lang.com/)_.

_Descreva um teste para verificação de correto funcionamento do sistema considerando este requisito de sincronismo por meio de botão, contemplando pré-condição, etapas do teste e pós-condição, de forma similar ao realizado em atividades anteriores (Dica: como não terá o canal de comunicação com o computador, podem utilizar o led da placa para indicar a transmissão e recepção de informações)_.
A ideia é descrever o teste primeiro antes da implementação, de acordo com o TDD visto na atividade passada.

### 1.2. Detecção de Colisão

Reflita inicialmente se vocês consideram o sincronismo feito por botão algo perfeito, ou se ele pode falhar.
_Será que é necessário fazer um sincronismo periódico?_

Nos casos em que há problemas de sincronismo, podemos ter o cenário de colisão: quando as duas placas tentam transmitir ao mesmo tempo.
Para lidar com este problema, a proposta é elaborar uma detecção de colisão: logo antes de transmitir a mensagem completa, ou após transmitir cada caractere, podemos ouvir o canal (modo de recepção) para verificar se não há alguém já transmitindo, e não iniciar a transmissão caso o canal de comunicação esteja ocupado.

_Elabore um diagrama de transição de estados (versão 2) para modelar como as duas placas irão interagir com o sincronismo por botão e a detecção de colisão, considerando os diversos estados possíveis e os eventos que determinam as transições de estados (vocês podem utilizar o D2 diagrams visto em atividade anterior: https://play.d2lang.com/)_.

_Descreva um teste para verificação de correto funcionamento do sistema considerando este requisito de detecção de colisão, contemplando pré-condição, etapas do teste e pós-condição, de forma similar ao realizado em atividades anteriores (Dica: é possível mapear os estados mais relevantes a comportamentos do led da placa para observar o seu funcionamento?)_.

### 1.3. Verificação de Integridade

Reflita inicialmente o que ocorre com as mensagens transmitidas e recebidas em caso de colisão.

Nos casos em que há problemas de colisão, as mensagens podem não ser recebidas de forma completa.
Para lidar com este problema, a proposta é elaborar uma verificação de integridade: no início da mensagem, podemos enviar um hash da mensagem ou pelo menos o tamanho total da mansagem em caracteres, para que o receptor possa verificar se recebeu todos os caracteres de forma íntegra.
Questão para reflexão: _a verificação de integridade de conteúdo é suportada pela verificação de tamanho da mensagem recebida em caracteres?_

_Elabore um diagrama de transição de estados (versão 3) para modelar como as duas placas irão interagir com o sincronismo por botão, a detecção de colisão e a verificação de integridade, considerando os diversos estados possíveis e os eventos que determinam as transições de estados (vocês podem utilizar o D2 diagrams visto em atividade anterior: https://play.d2lang.com/)_.

_Descreva um teste para verificação de correto funcionamento do sistema considerando este requisito de verificação de integridade, contemplando pré-condição, etapas do teste e pós-condição, de forma similar ao realizado em atividades anteriores (Dica: podemos mapear a correta verificação de integridade a comportamentos da placa?)_.

## Etapa 2: Desenvolvimento Orientado a Testes

A partir da modelagem realizada e dos testes planejados, faça o desenvolvimento da solução para contemplar os 3 requisitos e passar nos 3 testes descritos.

O uso de IA Generativa é incentivado: _veja a diferença entre fazer prompts sem fornecer os requisitos e testes planejados, ou usar prompts com os diagramas e testes planejados_.

Além dos testes de cada requisito em cada etapa, faça **testes de regressão** também, para garantir que os requisitos das etapas anteriores estão funcionando (Dica: podemos ter modos de operação diferentes para testar diferentes features e não nos confundirmos com os comportamentos dos leds em cada situação).
Isto é: se o sincronismo continua funcionando após a integração da detecção de colisão, e se o sincronismo e a detecção continuam funcionando após a adição da verificação de integridade.

_Faça o upload de todos os códigos no repositório_ (pode ser em branches diferentes, ou até organizar em pull requests as diferentes features).

_Vocês devem adicionar todas as evidências de funcionamento (como por exemplo capturas de tela e fotos) dos testes realizados, mostrando todos os testes realizados no README.
As imagens e outras evidências de funcionamento devem estar descritas no README e devem estar em uma pasta chamada "results" no repositório._
