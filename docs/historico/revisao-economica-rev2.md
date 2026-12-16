# Revisão econômica · 2.0

> Documento da [revisão acadêmica 2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0). Consulte o [projeto atual](../../README.md) para a placa de 12 bits.


A revisão 1.1 é a referência histórica para a comparação abaixo. A revisão 2.0 é a versão publicada neste repositório.

## Requisitos e simplificações

| Categoria | Conteúdo |
|---|---|
| Acadêmico | Binário e BCD, paridade, complemento de dois no HC283, comparação no HC85, decodificação no HC138 e CD4511, síntese combinacional e Karnaugh, VHDL e simulação. O Nano faz interface serial-paralela. |
| Funcional | Janela lógica de leitura de 3 s, score/limiar, faixa 1–7, indicações, botão, reed, tamper e alarme. Trava energizada para liberar e cancela se a condição lógica cair. |
| Elétrico | 5 V regulados, compatibilidade UART, entradas polarizadas e condicionadas, 100 nF local, fusível e diodos de roda livre. Corrente da bobina fora da protoboard e pinos de transistores verificados. |
| Decisões da 1.1 | TRACO DC/DC específico, supervisor MCP120 com limiar, driver TC4427A, dois MOSFETs e atuador de serviço contínuo. Essas escolhas facilitavam uma aplicação maior e complicavam a compra da maquete. |
| Revisão 2.0 | LM2596 pré-montado, IRLZ44N direto com corrente de gate limitada, BC337-40 no buzzer, AS608 como compra principal, FEC-91 com janela RC, dois arrays resistivos e resistor comum dos LEDs de usuário. |

Na seção 2.5, o enunciado descreve energização enquanto a expressão da trava for verdadeira. Essa interpretação corresponde a `UNLOCK` no núcleo. A FEC-91 indicada no próprio material tem variantes de varejo com limite de 10 s. A **corrente** agora cessa ao expirar a janela mesmo com `UNLOCK` alto. A porta lógica e o exercício de Karnaugh continuam iguais. A janela tem rearme analógico. Com o botão mantido depois de ligar, solte e aguarde `COIL_WINDOW` alto para liberar. Rampas muito lentas e subtensão deixam de ter o limiar dedicado da 1.1 e precisam ser conferidas no módulo comprado. [Enunciado auditado](auditoria-rev2.md) · [Dimensionamento](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v2.0/docs/dimensionamento.md)

O DIP fecha para GND e entrega diretamente `NOT THRESH` ao HC283, preservando ON como 1 no valor apresentado. Três NOR de U9 viram inversores de ID3, E_PAR e NT. U1 ganha um inversor Schmitt para a janela e U7 usa sua última AND para aplicar a janela ao comando. Isso elimina U3 sem transferir o cálculo ao firmware. U4, U5, U10, U11 e o núcleo de decisão continuam presentes. Logisim, VHDL, firmware e seus testes foram mantidos byte a byte.

## Comparação quantitativa

| Métrica | 1.1 arquivada | 2.0 canônica | Redução |
|---|---:|---:|---:|
| Peças no esquemático, sem flags | 101 | 76 | 25 (24,8%) |
| CIs discretos, sem Nano e conversor | 13 | 10 | 3 (23,1%) |
| CIs DIP do núcleo e da potência | 12 | 10 | 2 (16,7%) |
| Terminais descritos no CSV, incluindo NC | 400 | 346 | 54 (13,5%) |
| Terminais ligados, excluindo NC | 373 | 324 | 49 (13,1%) |
| Redes elétricas com terminais ligados | 95 | 86 | 9 (9,5%) |
| Resistores axiais | 43 | 23 | 20, com adição de 2 arrays |
| Capacitores físicos | 20 | 16 | 4 |
| Custo estimado no cenário de componentes e montagem | R$ 535,24 | R$ 388,75 | **R$ 146,49 (27,4%)** |

Os números de interconexões vêm das duas netlists do KiCad. As quantidades de fios efetivos dependem do arranjo da protoboard. Reúso dos barramentos de alimentação reduz fios de distribuição. O laço fora da matriz adiciona fixação, mas mantém a corrente do solenoide fora de contatos de protoboard. A montagem dispensa suporte roscado especial e mola adicional porque a FEC-91 tem lingueta com retorno.

### Base de estimativa de custo

Os dois valores separam compra de componentes de frete. A base comum de **R$ 326,02** inclui AS608, Nano, fonte, dez DIP, display, DIP switch, contatos, bornes e headers, fusível e suporte, duas matrizes, cabo, adaptador, suporte de maquete, Q1 e oito LEDs. É uma base de bancada padronizada para comparação. Usa o AS608 e não o SEN0188, pois a BOM arquivada já cotava AS608 como primeira compra nacional. Usa o Delta, atuador indicado na BOM 1.1. HES aparece no arquivo histórico como reaproveitamento.

| Grupo que muda | 1.1, R$ | 2.0, R$ |
|---|---:|---:|
| Atuador | 130,46 | 38,04 |
| Conversor | 30,25 | 11,50 |
| Supervisor e driver | 13,09 | 0,00 |
| U3 | 3,51 | 0,00 |
| Segundo transistor | 7,00 | 0,40 |
| Resistores e arrays | 5,16 | 4,36 |
| Capacitores | 10,15 | 5,50 |
| Diodos de roda livre | 1,60 | 0,80 |
| Buzzer | 8,00 | 2,13 |
| Subtotal que muda | 209,22 | 62,73 |

Para itens importados da 1.1, adotou-se **R$ 5,50 por US$ 1** como cenário comum e US$ 5,50 de estimativa para o TRACO. Delta US$ 23,72, MCP120 US$ 0,60 e TC4427A US$ 1,78 são referências unitárias. Buzzer e valores avulsos são reservas. Tributos de importação e frete internacional ficam fora do subtotal, portanto a estimativa histórica não representa total desembarcado. Um cenário ilustrativo com quatro entregas nacionais de R$ 20 em cada revisão e mais R$ 80 de logística internacional na 1.1 daria R$ 715,24 ante R$ 468,75. Cupons, compra em lote e CEP mudam esses números. [Delta](https://www.digikey.com/en/products/detail/delta-electronics/DSOL-1151-12C/18661280) · [MCP120](https://br.mouser.com/pt/ProductDetail/Microchip-Technology/MCP120-475HI-TO?qs=YUl711QUJY3nmifS%2FBq1cQ%3D%3D) · [TC4427A](https://www.digikey.com/en/products/detail/microchip-technology/TC4427ACPA/418665) · [Compra 2.0](bom-rev2.md)

### Dificuldade e compromissos

Na revisão 1.1, conversor, supervisor, driver e atuador davam motivo para buscar distribuidor de importação e a montagem da carga exigia lingueta e suporte com fixação própria. Na 2.0 há cotação nacional dos blocos de maior custo e dos DIP menos comuns. HCT14, HC283, HC85, MOSFET logic-level e arrays exigem atenção na seleção. Ainda é preciso confirmar potência real do módulo LM2596, variante e chicote do AS608, fuga de C19, corrente do buzzer e condição da FEC-91. O regime repetitivo da bobina não está publicado na ficha do vendedor. A demonstração deve usar pulsos isolados até verificar a carga.

## Evidências

| Verificação executada | Resultado |
|---|---|
| Logisim Evolution 5.0.0 | Tabela do circuito real com 131.072 vetores, comparada com o oráculo. |
| GHDL 6.0.0 | 131.072 vetores, teste de ciclo e síntese do núcleo. |
| Host e Arduino AVR | 65.536 scores, 1.000 IDs, 100 cruzamentos e falhas UART. Compilação Nano ATmega328P, 3.858 bytes de flash e 154 bytes de RAM estática. |
| KiCad 10.0.8 | ERC com 0 violações, 326 ligações e 11 valores críticos checados, CSV reproduzido. Um mutante com as duas ligações de C19 trocadas foi rejeitado pelo teste de pinos. |
| ngspice 47 | Modelo da janela de 20 ms na partida com pedido mantido, corte após 0,98 s em pedido longo, cancelamento e 5,42 s no canto matemático. A variante com R24 de 270 kΩ falhou na checagem. |

Montagem em bancada e gravação ficam pendentes. A enumeração do Arduino CLI não encontrou placa. A prova física inclui ajuste de 5 V e margem elétrica da UART, ausência de pulso espúrio nas rampas reais, tempo útil e rearme da janela e corrente, temperatura e retorno da lingueta. [Procedimento e critérios](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v2.0/docs/montagem.md)
