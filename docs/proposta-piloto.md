# Piloto de fechadura por impressão digital

## Objetivo

Fabricar um lote piloto para medir a viabilidade de uma fechadura educacional com processamento biométrico no leitor e decisão de acesso em lógica digital independente. A revisão 3.0 representa 4.095 usuários com um identificador de 12 bits. O piloto também fornece material reproduzível para ensino de lógica combinacional, interfaces embarcadas e fabricação de PCB.

## Escopo

- Fabricar e montar protótipos THT de quatro camadas a partir do projeto KiCad. Confirmar cotação, montagem e fixação com o fabricante antes do lote.
- Usar um AS608 identificado para ensaiar a cadeia de ponta a ponta com a capacidade do lote. Ensaiar os limites do barramento com quadro UART sintético e leitor desconectado.
- Qualificar um leitor para a meta de 4.095 usuários. A oferta de pelo menos 4.095 referências, busca 1:N, tempos de resposta com a base cheia, protocolo, consumo e níveis UART são critérios de seleção.
- Registrar as medidas com carga resistiva e com a FEC-91. Documentar tensão na partida, corrente, corte de pulso, rearme, temperatura e comportamento de porta e gabinete.

## Custo e fornecimento

O projeto reaproveita Nano, fonte, conectores, contatos, display, LEDs e estágio de potência. A extensão é feita com quatro CIs THT de catálogo e passivos. A área da placa cresce de 130 × 100 mm para 130 × 130 mm. A montagem manual continua viável com soquetes comerciais. Os links a seguir registram referências de compra, sujeitas a confirmação no orçamento do lote. [SN74HC595N na Achei Componentes](https://www.acheicomponentes.com.br/circuito-integrado-sn74hc595n-dip-16-texas) · [SN74HC86N na Nenotech](https://www.nenotech.com.br/produtos/circuito-integrado-sn74hc86n-dip-14/) · [SN74HC688N na DigiKey Brasil](https://www.digikey.com.br/pt/products/detail/texas-instruments/SN74HC688N/376845)

O módulo B1 da Duodigit é uma referência comercial brasileira de capacidade, com até 5.000 impressões digitais no catálogo. Sua disponibilidade e a integração com J1 e com a ponte exigem avaliação. [Catálogo Duodigit](https://duodigit.com.br/wp-content/uploads/2015/01/Catalogo-sistema-biometrico5.pdf)

## Resultados esperados

A entrega do piloto inclui o projeto editável, BOM, Gerbers, furação, firmware, testes de regressão e relatório de bancada. A aceitação de 4.095 cadastros exige preencher e consultar a base do leitor selecionado, medir a latência com a base cheia e verificar os registros nos limites da faixa. A contagem de pessoas pressupõe um template por pessoa. Os testes no GitHub usam dados sintéticos.
