# Fechadura por impressão digital

Projeto de eletrônica digital para pesquisa e ensino. Um leitor biométrico identifica a digital, o Arduino Nano valida a resposta pela UART e a lógica da placa decide a autorização. A PCB de quatro camadas integra o controle de acesso, o alarme e a janela de energização do fecho de 12 V.

**Revisão 3.0 para piloto.** A lógica representa **4.095 IDs de usuário** em 12 bits, com o zero reservado. O número de digitais que podem ser cadastradas depende do leitor. A pré-release reúne o projeto verificado em software e os arquivos de fabricação. O protótipo e a capacidade biométrica máxima ainda precisam de ensaios físicos. [Pré-release v3.0.0-rc.1](https://github.com/PedroAdgs/fechadura-eletronica-digital/releases/tag/v3.0.0-rc.1)

![Vista isométrica renderizada da PCB rev. 3.0 no KiCad](docs/assets/pcb-rev3.png)

**PCB compacta SMD.** A variante de 80 × 80 mm integra o ATmega328P e mantém o mesmo núcleo de 12 bits. [Projeto e montagem da placa compacta](docs/pcb-smd.md)

## Como funciona

1. O leitor captura a impressão digital e busca a correspondência na própria base.
2. O Nano valida o quadro UART e publica ID, pontuação, paridade e validade.
3. A placa verifica o ID, a paridade e o limiar do DIP. A autorização biométrica ou o botão interno gera o pedido de abertura.
4. Os contatos de porta e gabinete condicionam `UNLOCK`. Uma janela em hardware limita a corrente da bobina em J7.

[Contrato de sinais e equações](docs/especificacao.md)

## Por onde começar

| Quero | Consulte |
| --- | --- |
| Abrir o projeto eletrônico | [Projeto KiCad](kicad/fechadura.kicad_pro) · [Esquemático](kicad/fechadura.kicad_sch) · [Guia da PCB](docs/pcb.md) |
| Simular o núcleo ou executar os testes | [Guia de desenvolvimento](docs/desenvolvimento.md) · [Resultados de validação](docs/validacao.md) |
| Orçar ou montar um protótipo | [BOM da rev. 3.0](docs/bom.md) · [Arquivos CAM](https://github.com/PedroAdgs/fechadura-eletronica-digital/releases/tag/v3.0.0-rc.1) · [Roteiro de bancada](docs/montagem.md) |
| Avaliar a proposta de pesquisa | [Plano do piloto](docs/proposta-piloto.md) |
| Consultar o trabalho acadêmico de 4 bits | [Revisão canônica v2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0) · [Guia acadêmico em PDF](docs/historico/guia-proposta-1-rev2.pdf) |

## Executar a verificação

Com as [ferramentas instaladas](docs/desenvolvimento.md#ferramentas), execute na raiz do repositório.

```sh
make -j4 verificar LOGISIM_JAR=/caminho/logisim-evolution-5.0.0-all.jar
make fabricacao pdf
```

O primeiro comando executa as verificações de lógica, firmware e placa. O segundo gera os Gerbers, a furação e o PDF do esquema em `build/`.

[Documentação completa](docs/README.md) · [Histórico de versões](CHANGELOG.md) · [Como contribuir](CONTRIBUTING.md)
