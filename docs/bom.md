# Lista de materiais · revisão 3.0

Use a [BOM da PCB em CSV](bom-pcb.csv) para cotar e montar a placa de 12 bits. O arquivo usa ponto e vírgula como separador e inclui as referências, quantidades, valores e footprints do KiCad. Na verificação da pré-release, as 91 referências elétricas da BOM coincidiram com a placa e a netlist.

| Grupo | O que conferir antes de comprar |
| --- | --- |
| Circuitos integrados | U13 em PDIP-16, U14 e U15 em PDIP-14 e U16 em PDIP-20. Confira o código completo e a pinagem da variante escolhida. |
| Interface do leitor | Modelo, protocolo, ordem do chicote, alimentação, níveis UART e número de posições de cadastro. |
| Alimentação e acionamento | Conversor LM2596 externo, fusível F1 e carga de 12 V de acordo com o [dimensionamento](dimensionamento.md). |
| Itens mecânicos | Gabinete, espaçadores M3, fixação do atuador e folga para o USB do Nano. |

O [guia da PCB](pcb.md#componentes-de-referência) relaciona os componentes de referência à documentação dos fabricantes. Para comprar o lote piloto, confirme disponibilidade e preço com a revisão anotada na cotação. Consulte as estimativas de 2026 da placa de 4 bits no [histórico da revisão 2.0](historico/bom-rev2.md).
