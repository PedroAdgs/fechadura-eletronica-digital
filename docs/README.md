# Documentação da fechadura

A documentação da revisão 3.0 acompanha o projeto de 12 bits. Use o [contrato de sinais](especificacao.md) como referência para alterações no firmware, nas simulações e na placa.

## Revisão 3.0 · projeto de 12 bits

| Documento | Conteúdo |
| --- | --- |
| [Especificação](especificacao.md) | Arquitetura, interface UART, sinais e equações do núcleo. |
| [Placa e fabricação](pcb.md) | Camadas, regras de fabricação, conectores e montagem da PCB. |
| [PCB compacta SMD](pcb-smd.md) | ATmega328P integrado, ISP e fabricação em 80 × 80 mm. |
| [BOM](bom.md) e [interconexões](interconexoes.csv) | Lista de peças da placa e relações pino a pino da netlist. |
| [Dimensionamento](dimensionamento.md) | Alimentação, condicionamento da UART, janela da bobina e modelos elétricos. |
| [Montagem e ensaios](montagem.md) | Preparação da bancada, verificações de partida, casos funcionais e cadastro. |
| [Desenvolvimento](desenvolvimento.md) | Ferramentas, comandos, simulação interativa e saídas geradas. |
| [Validação](validacao.md) | Resultados reproduzidos e medições pendentes. |
| [Proposta de piloto](proposta-piloto.md) | Objetivo, sequência de trabalho, entregas e critérios de aceitação. |

## Revisão acadêmica · projeto de 4 bits

O marco acadêmico canônico está na [tag v2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0), com os respectivos arquivos de fabricação e montagem. Os documentos abaixo registram os requisitos, componentes e estimativas daquela revisão.

- [Guia acadêmico em PDF](historico/guia-proposta-1-rev2.pdf)
- [Auditoria do enunciado e do circuito](historico/auditoria-rev2.md)
- [BOM e estimativas de compra de 2026](historico/bom-rev2.md)
- [Comparação econômica entre as revisões 1.1 e 2.0](historico/revisao-economica-rev2.md)

Na estação de trabalho, `documento/` guarda os materiais originais, `archive/rev1.1.zip` preserva a revisão 1.1, `relatorio/` contém os materiais do relatório e `entrega/` reúne os pacotes preparados localmente. O Git ignora esses diretórios.
