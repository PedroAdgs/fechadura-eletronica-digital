# Plano de piloto · fechadura por impressão digital

## Objetivo

Avaliar a viabilidade de fabricar e montar um lote piloto no Instituto Federal. O projeto reúne três atividades de ensino e pesquisa aplicada. O leitor faz a identificação biométrica, a ponte embarcada valida o protocolo e um circuito digital dedicado decide o acesso.

A revisão 3.0 representa 4.095 usuários com um ID de 12 bits. O número de pessoas atendidas depende da capacidade do leitor e da quantidade de templates por pessoa.

## Etapas e entregas

| Etapa | Entrega | Critério de conclusão |
| --- | --- | --- |
| Cotação e preparação | BOM, pacote CAM identificado por versão e proposta de fabricação. | Fabricante confirma quatro camadas, acabamento, furação, dimensões e condições de fornecimento. |
| Montagem do protótipo | Unidade THT montada e ficha de bancada. | Continuidade, polaridades, 5 V sob carga e partida conferidos com carga de teste em J7. |
| Integração do leitor | Chicote identificado, registro da UART e casos funcionais. | Leitor AS608 identificado opera dentro da capacidade do lote e a placa responde aos casos de autorização, botão, porta e gabinete. |
| Ensaio eletromecânico | Traços de tensão e corrente e registro do movimento. | Corte do pulso, rearme, temperatura e retorno da lingueta registrados nas condições da unidade ensaiada. |
| Capacidade máxima | Relatório com leitor qualificado e base preenchida. | Busca em base com 4.095 templates, conferência de IDs de fronteira e ACK dentro do prazo do firmware. |

Os testes de fronteira do barramento podem usar quadros UART sintéticos com o leitor desconectado. A etapa de capacidade máxima exige busca no leitor selecionado. [Resultados já verificados e critérios de bancada](validacao.md)

## Recursos e fornecimento

A expansão reaproveita Nano, conversor, conectores, contatos, display, LEDs e estágio de potência. A PCB passa de 130 × 100 mm para 130 × 130 mm. A lógica de 12 bits acrescenta um SN74HC595N, dois SN74HC86N, um SN74HC688N e passivos. O orçamento deve considerar placa, componentes, montagem, chicotes, gabinete e unidades para ensaio. [BOM da revisão 3.0](bom.md) · [Especificação de fabricação](pcb.md#fabricação)

O módulo B1 da Duodigit é uma referência de mercado com até 5.000 impressões digitais no catálogo. A seleção do leitor exige confirmar disponibilidade, busca 1:N, tempos com base cheia, consumo, protocolo e níveis UART compatíveis com a interface. [Catálogo Duodigit](https://duodigit.com.br/wp-content/uploads/2015/01/Catalogo-sistema-biometrico5.pdf)

## Encerramento

O piloto deve entregar fontes editáveis, BOM, arquivos CAM, firmware, testes reproduzíveis e relatório de bancada. O relatório vincula cada resultado à unidade ensaiada, à revisão do projeto e à variante do leitor.
