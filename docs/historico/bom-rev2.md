# Lista de compras · revisão 2.0

> Documento da [revisão acadêmica 2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0). Consulte o [projeto atual](../../README.md) para a placa de 12 bits.


Use a [BOM da PCB](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v2.0/docs/bom-pcb.csv) para comprar componentes da placa. O orçamento abaixo é da montagem em protoboard e inclui os materiais dessa versão.

A referência é a compra de **um protótipo**. Valores em reais são por peça, salvo no bloco de montagem. Cotações consultadas em 26/11/2026, arredondadas quando indicado. Preços de reserva são estimativas para fechar orçamento com o vendedor. Confirme o estoque, a variante, quantidade mínima e o frete pelo CEP antes de pagar.

## Módulos e semicondutores

| Ref. | Qtd. | Especificação mínima | R$ unit. | Compra ou alternativa |
|---|---:|---|---:|---|
| Leitor J1 | 1 | AS608 óptico com chicote, alimentação de 5 V e perfil UART EF01 da ponte | 113,90 | [MakerHero 9SSB4](https://www.makerhero.com/produto/modulo-leitor-de-impressao-digital/), anuncia 240 posições. Confirme pinagem e níveis do lote. |
| A1 | 1 | Nano clássico ATmega328P, 16 MHz, 5 V, Optiboot, cabeçalho padrão | 37,96 | [Usinainfo 10141](https://www.usinainfo.com.br/placas-arduino-compativel/placa-nano-v3-compativel-arduino-com-usb-c-5v-16mhz-ch340c-8732.html), confirme chip e bootloader. Reaproveite o do laboratório se disponível. |
| Fonte J6 | 1 | 12 VCC / 2 A regulada, isolada, plugue compatível | 28,40 | [MakerHero](https://www.makerhero.com/produto/fonte-dc-chaveada-12v-2a-plug-p4/). Pode seguir no mesmo pedido do leitor. |
| U12 | 1 | Módulo LM2596 ajustável pronto, quatro terminais, 12 V → 5 V, ≥0,5 A sustentado | 11,50 | [Usinainfo, módulos](https://www.usinainfo.com.br/fonte-de-alimentacao-550). [Piscaled MOD-LM2596](https://www.piscaled.com.br/conversor-de-tensao-dc-dc-buck-abaixadorstep-down-lm2596) a R$ 7,29, compensa se houver retirada ou pedido no mesmo fornecedor. |
| U1 | 1 | 74**HCT**14 DIP-14, limiares compatíveis com TI HCT14 | 2,57 | [Eletrodex](https://www.eletrodex.net/semicondutores/ci-s-logica/74hct/74hct14n-pth-hexa-inversor-schmitt-trigger), anúncio unitário. A variante HC exige outros limiares. |
| U2 | 1 | 74HC86 DIP-14 | 5,29 | [Eletrodex, lógica PTH](https://www.eletrodex.net/semicondutores/ci-s-logica?pg=1). |
| U4 | 1 | 74HC283 DIP-16, pinagem CD74HC283E | 6,15 | [Eletrônica System](https://www.eletronicasystem.com.br/produto/ci-74hc283-circuito-integrado), anúncio unitário. |
| U5 | 1 | 74HC85 DIP-16, pinagem CD74HC85E | 5,41 | [Eletrônica System](https://www.eletronicasystem.com.br/produto/ci-74hc85-circuito-integrado-74hc85) junto com U4. [Proesi](https://www.proesi.com.br/mm74hc85-circuito-integrado-dip-16) tem alternativa MM74HC85. |
| U6, U7 | 2 | 74HC08 DIP-14 | 4,62 | [Eletrodex, lógica PTH](https://www.eletrodex.net/semicondutores/ci-s-logica?pg=1). |
| U8 | 1 | 74HC32 DIP-14 | 2,35 | [Eletrodex, lógica PTH](https://www.eletrodex.net/semicondutores/ci-s-logica?pg=1). |
| U9 | 1 | 74HC02 DIP-14 | 3,50 | [Eletrodex](https://www.eletrodex.net/semicondutores/ci-s-logica/74hc/74hc02-quadruplo-2-input-nor-port), selecione PTH. |
| U10 | 1 | 74HC138 DIP-16, saídas ativas em baixo | 10,83 | [Eletrodex, CIs especiais](https://www.eletrodex.net/semicondutores/ci-s-especiais). |
| U11 | 1 | CD4511BE DIP-16 | 5,90 | [Loja Uninter](https://www.lojauninter.com/produto/ci-7-seg-led-decod-drvr-16-dip-cd4511be/). Uma variante equivalente no mesmo carrinho requer pinagem e glifos compatíveis. |
| J7, carga | 1 | FEC-91, 12 VCC, 0,5 A, máximo 10 s, lingueta superior | 38,04 | [Usinainfo 09552](https://www.usinainfo.com.br/mini-fechadura-eletrica-solenoide/fechadura-eletrica-solenoide-12v-nf-compacta-fec-91-lingueta-superior-8073.html). A inferior 07753 é alternativa com mesma ficha elétrica publicada e orientação diferente. |
| Q1 | 1 | IRLZ44N TO-220 logic-level, RDS(on) especificado a 4 V | 7,00 | [TiggerComp](https://tiggercomp.com.br/novaloja2/irlz44n-original), peça avulsa. IRFZ44N não tem a especificação de condução exigida. |
| Q2 | 1 | BC337-40 TO-92, pinos C-B-E | 0,40 | [Mult Comercial](https://www.multcomercial.com.br/transistor-bc337-40-to-92.html) ou [GSV](https://www.gsveletronica.com.br/transistor-bc337-40). Confirme a pinagem quando trocar de fabricante. |
| D9, D10 | 2 | 1N5819 Schottky DO-41, ≥1 A / 40 V | 0,40 est. | Consolide com passivos. A faixa do cátodo vai à alimentação da carga. |
| BZ1 | 1 | Buzzer ativo de dois pinos, 5 V, corrente ≤20 mA, polarizado | 2,13 est. | [Cotação Eletrobots](https://eletrobots.com.br/produto/buzzer-5v-ativo/). O anúncio não dá corrente. Peça confirmação ou qualifique uma unidade em 5 V antes de instalar. |
| DS1 | 1 | Vermelho de 1 dígito, cátodo comum, mapa SC56-11SRWA | 4,50 est. | [Kingbright, mapa de pinos](https://kingbrightusa.com/images/catalog/SPEC/SC56-11SRWA.pdf). [5161AS no varejo](https://www.ryndackcomponentes.com.br/display-7-segmentos-vermelho-catodo-comum-fundo-preto-0-56-5161as.html), confira o mapa real de a–g e os cátodos. |
| D1–D8 | 8 | LED vermelho THT de baixa corrente, tensão reversa ≥5 V | 0,18 est. | Consolide com passivos. Selecione indicação visível com 2 mA. |

Para o AS608, confirme VIN e nível dos pinos separadamente. O anúncio de 5 V de alimentação não especifica o limite de RX/TX. O circuito envia nominalmente 3,15 V e recebe por Schmitt HCT. Para substituir o leitor, procure a mesma interface elétrica e respostas de tamanho fixo a 0F/01/02/04. O [manual DFRobot](https://dfimg.dfrobot.com/nobody/wiki/f4fd9de3830b858d4c661a6f12acf305.pdf) documenta o perfil de protocolo. O [manual GROW R307S](https://robu-prod-media.s3.ap-south-1.amazonaws.com/uploads/2024/08/R307S-fingerprint-module-user-manual.pdf) é outra referência para qualificar uma peça identificada. [Montagem](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v2.0/docs/montagem.md)

## Passivos e montagem

| Ref. | Qtd. | Especificação | R$ unit. ou reserva | Aquisição |
|---|---:|---|---:|---|
| R1, R17 | 2 | 330 Ω e 560 Ω, respectivamente, 1%, axial | 0,12 | Junte passivos e terminais em um único pedido. |
| R2 | 1 | 100 kΩ | 0,12 | Idem. |
| R3–R5 | 3 | 470 Ω | 0,12 | Idem. |
| R9–R15 | 7 | 1 kΩ | 0,12 | Idem. |
| R16, R23, R26 | 3 | 1,5 kΩ | 0,12 | Idem. |
| R24 | 1 | 27 kΩ, **1%** | 0,12 | Valor da janela. |
| R25, R38, R39 | 3 | 10 kΩ | 0,12 | Axial. |
| R27, R28, R29 | 3 | 1,2 kΩ, 330 kΩ, 47 kΩ, respectivamente | 0,12 | Axial. |
| RN1, RN2 | 2 | 8 × 10 kΩ **bussed** com pino 1 comum, SIP-9, passo de 2,54 mm | 0,80 | [Baú da Eletrônica](https://www.baudaeletronica.com.br/produto/rede-resistiva-10k-2-9p81.html), [alternativa Fornell](https://www.fornell.com.br/componentes-eletronicos/resistores/redes-resistivas/). Confirme estoque e versão 8+1. |
| C1–C3, C8, C9, C11–C18 | 13 | 100 nF, cerâmico ≥16 V, THT | 0,30 est. | Um por DIP, mais os três filtros de entrada. |
| C5 | 1 | 47 µF / ≥16 V, eletrolítico radial | 0,45 est. | Reserva local em 5 V. |
| C6 | 1 | 100 µF / 25 V, eletrolítico radial | 0,65 est. | Reserva local em 12 V. |
| C19 | 1 | 100 µF / **10 V**, ±20%, radial, fuga em regime ≤10 µA | 0,50 est. | [Proesi, formato 100 µF/10 V](https://www.proesi.com.br/capacitor-eletrolitico-100uf-10v-105). Confira série com a fuga especificada antes da compra. |
| SW1 | 1 | DIP switch 4 vias SPST, passo DIP-8, pares 1–8, 2–7, 3–6 e 4–5 | 2,50 est. | Genérico THT. Verifique continuidade por par. |
| F1 e suporte | 1 + 1 | Fusível retardado T1,25 A 5 × 20 e porta-fusível | 4,00 conjunto est. | Monte em linha. |
| J1, J5 | 2 | Headers 4 e 6 vias, 2,54 mm | 2,00 conjunto est. | Pode cortar uma tira de 40. |
| J2–J4, J6, J7 | 5 | Borne 2 vias, passo 5,08 mm | 1,20 est. | Ligue à matriz por fios se os pinos forem grossos. J6/J7 podem usar bornes em linha. |
| Contatos externos | 3 | Botão NA, reed com ímã que fecha na presença, microinterruptor COM/NA | 15,50 conjunto est. | Exemplo reed MC-38 e microinterruptor KW11. Consolide com o atuador. |
| Protoboard | 2 | 830 pontos, passo 2,54 mm | 12,79 | [Usinainfo 07045](https://www.usinainfo.com.br/protoboard/protoboard-830-pontos-para-montagem-de-projetos-3733.html), pode usar as do laboratório. |
| Cabos e suporte | 1 lote | Jumpers, fio de potência, cabo USB de dados, adaptador P4, fixação da lingueta | 26,00 lote est. | Reserva de 10 + 8 + 3 + 5. Reaproveite componentes e material de maquete. |

Resistores axiais de 1/4 W são suficientes. Use 1% em R1, R17 e R24. O projeto usa somente componentes inseríveis ou módulos comprados prontos. Os nomes de pinos e os valores passam pelo [mapa de interconexões](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v2.0/docs/interconexoes.csv). Os símbolos PWR_FLAG fazem parte do ERC e ficam fora da compra.

## Fechamento da compra

O orçamento de peças e montagem é **R$ 388,75** antes de frete. Onde a loja vende passivos em embalagens de 10 ou 25, calcule a quantidade de embalagens para cada valor. Se o laboratório já tiver peças, o custo de compra cai pelo valor abatido. Uma primeira divisão de pedidos é leitor e fonte na MakerHero, Nano, fecho, LM2596 e protoboards na Usinainfo, 74HC283/85 na Eletrônica System e o restante no menor número de lojas que confirmarem a lista. Compre HCT14 e portas no mesmo pedido quando houver estoque. Compare o frete antes de abrir um pedido separado de array, MOSFET ou buzzer. Os preços unitários de referência podem vir de lojas diferentes.

Para uma estimativa, quatro remessas locais a R$ 20 dariam **R$ 468,75**. Esse valor é um cenário e não uma tarifa consultada para o seu CEP. Se o conjunto de itens só fechar em cinco remessas, some outra remessa. Reservas estimadas e produtos com variante a confirmar estão identificados na tabela. [Comparação com a 1.1](revisao-economica-rev2.md)
