# Auditoria do material e defesa do circuito

> Documento da [revisão acadêmica 2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0). Consulte o [projeto atual](../../README.md) para a placa de 12 bits.


O enunciado fornecido na disciplina tem 28 páginas. A leitura cobriu a fundamentação, as duas propostas e as seções finais. Os capítulos de Tocci, os arquivos Mermaid e o Markdown citados no PDF não estavam entre os arquivos entregues. Os diagramas incorporados e as tabelas foram conferidos diretamente no PDF.

## Proposta 1

| Trecho do PDF | Resultado da conferência e decisão |
|---|---|
| §§2.1–2.2, ID e paridade | BCD 0–9 representa um dígito. A autorização usa 1–7, com 8–9 ainda exibíveis e 10–15 reservados. A tabela XOR está correta. A leitura visual confirma Epar=0 e seu complemento igual a 1. A extração de texto do PDF omite a barra de negação. Síndrome 0 aprova o teste, síndrome 1 indica erro. |
| §§2.1 e 2.8, leitor | O AS608 voltou a ser a escolha de compra. AS608/DY50 é uma família comercial. J1 tem ordem própria e cada fio precisa ser identificado por função. A interface usa divisor no TX do Nano e recepção Schmitt HCT. O manual DFRobot é referência do perfil UART, e a unidade comprada ainda deve ser verificada. |
| §§2.1 e 2.3, score | A resposta de busca inclui dois bytes de PageID e dois de MatchScore. Recortar o byte baixo poderia fazer um score 256 parecer 0. A ponte limita em 255 antes de selecionar os quatro bits altos e converte IDs maiores que 15 no código bloqueado 15. |
| §2.3, soma | As duas contas do PDF dão respectivamente 19 e 13, com carry correto. A diferença de quatro bits é módulo 16. O bit mais significativo da diferença, isolado, não representa o sinal da diferença inteira. |
| §§2.4, 2.6, 2.7, usuário | O HC85 é inicializado com igualdade de cascata em 1 e desigualdades em 0. A entrada B0 está no pino 9 e B1 no 11. A tabela cita a sequência errada para B0–B3 e o pino 6 é saída de igualdade. A saída maior é pino 5. O HC138 recebe AUTH em G1 e G2A/G2B em 0. Assim, Y0 fica inativa quando o ID é zero. |
| §§2.4 e 2.6, display | Ligar LE a VALID diretamente faz o CI reter dados enquanto está alto. A descrição de retenção e o exemplo VHDL transparente divergem. Adotou-se LE=0, LT=1, BI=VALID_SCAN. O CD4511BE apaga 10–15 e usa `0011111` no 6 e `1110011` no 9, em ordem abcdefg. A saída em traço e os glifos de 6/9 do VHDL do PDF foram corrigidos. |
| §2.5, trava e alarme | A descrição operacional, as 16 linhas dos mintermos, os mapas e o VHDL concordam. As barras de negação são essenciais nas fórmulas tipografadas. O uso do botão com tamper ativo continua bloqueado. Porta aberta prolongadamente dispara alarme ao cessar o pedido. |
| §§2.7–2.8 e §4, estágio elétrico | A bobina e o diodo ficam em paralelo entre +12 V e D_LOCK. O orçamento de 350 mA faria um 7805 dissipar até 2,45 W. A 2.0 usa LM2596 pré-montado, IRLZ44N direto com corrente de gate limitada e BC337 no buzzer. Há roda livre, polarização e desacoplamento nas duas linhas. |
| §§2.5 e 2.8, duração | A função da trava exige pedido, porta fechada e ausência de tamper. A FEC-91 de varejo escolhida publica 0,5 A e até 10 s de pulso. Na 2.0, uma janela RC em portas aproveitadas limita a corrente da bobina. O comando UNLOCK mantém a tabela do professor. |
| §4, níveis e atraso | Para HC use os limites dos componentes e a carga de cada saída. Por exemplo, o CD74HC85 a 4,5 V exige VIH ≥ 3,15 V e VIL ≤ 1,35 V. A faixa do TD do leitor pede o HCT14 no receptor. A soma de atrasos típicos do PDF é uma estimativa. O atraso de assentamento do barramento e os transientes da montagem devem ser conferidos em bancada. |

## Derivação lógica

A ordem dos bits do mintermo é `A, B, P, Tamp`. A tabela dá as duas saídas de todos os estados do núcleo. No circuito completo, A é derivada da validação do barramento.

| m | ABPTamp | UNLOCK | ALARM |
|---:|:---:|---:|---:|
| 0 | 0000 | 0 | 1 |
| 1 | 0001 | 0 | 1 |
| 2 | 0010 | 0 | 0 |
| 3 | 0011 | 0 | 1 |
| 4 | 0100 | 0 | 0 |
| 5 | 0101 | 0 | 1 |
| 6 | 0110 | 1 | 0 |
| 7 | 0111 | 0 | 1 |
| 8 | 1000 | 0 | 0 |
| 9 | 1001 | 0 | 1 |
| 10 | 1010 | 1 | 0 |
| 11 | 1011 | 0 | 1 |
| 12 | 1100 | 0 | 0 |
| 13 | 1101 | 0 | 1 |
| 14 | 1110 | 1 | 0 |
| 15 | 1111 | 0 | 1 |

Cada célula abaixo tem o par `UNLOCK/ALARM`. Linhas e colunas em ordem Gray deixam visível a adjacência usada no agrupamento.

| AB ∖ PTamp | 00 | 01 | 11 | 10 |
|:---:|:---:|:---:|:---:|:---:|
| 00 | 0/1 | 0/1 | 0/1 | 0/0 |
| 01 | 0/0 | 0/1 | 0/1 | 1/0 |
| 11 | 0/0 | 0/1 | 0/1 | 1/0 |
| 10 | 0/0 | 0/1 | 0/1 | 1/0 |

- UNLOCK tem mintermos 6, 10 e 14. O par 6/14 dá `B·P·¬Tamp`. O par 10/14 dá `A·P·¬Tamp`. Pela distributiva, `P·¬Tamp·(A+B)`.
- ALARM tem mintermos 0, 1, 3, 5, 7, 9, 11, 13 e 15. O octeto das colunas 01 e 11 dá `Tamp`. O par 0/1 dá `¬A·¬B·¬P`. Por De Morgan, `Tamp + ¬((A+B)+P)`. O mesmo sinal REQ alimenta a porta AND da trava e a NOR do alarme.
- O carry vale `CONF >= THRESH` porque a soma de cinco bits vale `16 + CONF - THRESH`. Com CONF=0 e T=0 ocorre `10000` e a igualdade passa. Com CONF=0 e T=15 ocorre `00001` e a leitura é reprovada. Com CONF=15 e T=0 ocorre `11111` e passa.
- No KiCad, ON em SW1 aterra NT. O bit lógico T=1 tem complemento NT=0. Com a chave aberta, o pull-up em RN2 fornece NT=1 e o valor lógico de T é zero. U4 recebe NT diretamente e continua somando 1 no carry de entrada.
- O receptor verifica XOR de cinco bits. A detecção cobre quantidade ímpar de inversões dentro de ID e PAR. Inversões em número par podem se cancelar. CONF não participa dessa regra e o checksum UART tem escopo limitado ao pacote do sensor.
- O Logisim usa os modelos 74283, 7485 e 74138 como equivalentes lógicos dos CIs HC. O VHDL descreve suas funções. O CD4511BE é representado pela sua tabela ideal com BI, LE e LT nas condições fixas do esquemático.

## Proposta 2 no contexto do documento

A conversão Gray e a saturação de cinco bits estão consistentes. A tabela de ângulos põe 90° em 110 binário, enquanto o texto também associa 90° a 111. O mapa de emergência e spoofing coincide com as funções minimizadas `Emrg + F·Vlive·¬Llock` e `F·¬Vlive·¬Emrg`. Usar GS do 74HC148 isoladamente faria qualquer entrada ativa elegível aparecer como grupo ativo. Seria preciso decodificar a prioridade, ou obter a emergência das entradas dedicadas como faz o VHDL do PDF. O mux pode entregar 10–15 ao 4511, que apaga a indicação. Essas observações contextualizam o material, cujo ramo facial não faz parte da montagem. [SN74HC148](https://www.ti.com/lit/ds/symlink/sn74hc148.pdf) · [CD4511BE](https://www.ti.com/lit/ds/symlink/cd4511b.pdf)

## Referências primárias de bancada

- Leitor, pinagem do módulo e protocolo. [DFRobot SEN0188](https://wiki.dfrobot.com/sen0188/) · [Manual de protocolo e limites elétricos](https://dfimg.dfrobot.com/nobody/wiki/f4fd9de3830b858d4c661a6f12acf305.pdf) · [Arduino Nano A000005](https://docs.arduino.cc/resources/pinouts/A000005-full-pinout.pdf)
- CIs MSI e display. [CD74HC283](https://www.ti.com/lit/ds/symlink/cd74hc283.pdf) · [CD74HC85](https://www.ti.com/lit/ds/symlink/cd74hc85.pdf) · [SN74HC138](https://www.ti.com/lit/ds/symlink/sn74hc138.pdf) · [CD4511BE](https://www.ti.com/lit/ds/symlink/cd4511b.pdf) · [Kingbright SC56-11SRWA](https://kingbrightusa.com/images/catalog/SPEC/SC56-11SRWA.pdf)
- Portas. [SN74HCT14](https://www.ti.com/lit/ds/symlink/sn74hct14.pdf) · [SN74HC86](https://www.ti.com/lit/ds/symlink/sn74hc86.pdf) · [SN74HC04](https://www.ti.com/lit/ds/symlink/sn74hc04.pdf) · [SN74HC08](https://www.ti.com/lit/ds/symlink/sn74hc08.pdf) · [SN74HC32](https://www.ti.com/lit/ds/symlink/sn74hc32.pdf) · [SN74HC02](https://www.ti.com/lit/ds/symlink/sn74hc02.pdf)
- Potência. [LM2596](https://www.ti.com/lit/ds/symlink/lm2596.pdf) · [IRLZ44N](https://www.infineon.com/assets/row/public/documents/24/49/infineon-irlz44n-datasheet-en.pdf) · [BC337](https://diotec.com/tl_files/diotec/files/pdf/datasheets/bc337.pdf) · [1N5819](https://www.vishay.com/docs/88525/1n5817.pdf) · [FEC-91, especificação da variante](https://www.usinainfo.com.br/mini-fechadura-eletrica-solenoide/fechadura-eletrica-solenoide-12v-nf-compacta-fec-91-lingueta-superior-8073.html)
