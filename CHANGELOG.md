# Histórico de versões

## [v3.0.0-rc.1](https://github.com/PedroAdgs/fechadura-eletronica-digital/releases/tag/v3.0.0-rc.1)

Pré-release de engenharia para o piloto de 12 bits.

- IDs de usuário de 1 a 4095. A ponte converte o endereço de página do leitor para o ID por meio de `página + 1`.
- Lógica de autorização e paridade atualizada no VHDL, no Logisim e na PCB. O display de um dígito apaga para IDs de 10 a 4095.
- Placa THT de quatro camadas e 130 × 130 mm com registrador de saída para ID4–ID11 e detecção do byte alto.
- Projeto editável, testes e [pacote CAM de fabricação](https://github.com/PedroAdgs/fechadura-eletronica-digital/releases/download/v3.0.0-rc.1/fechadura-rev3.0-cam.zip). [Resultados de engenharia](https://github.com/PedroAdgs/fechadura-eletronica-digital/blob/v3.0.0-rc.1/docs/validacao.md)
- Fabricação do protótipo, ensaios de bancada e qualificação de um leitor para a capacidade máxima pendentes.

## [v2.0](https://github.com/PedroAdgs/fechadura-eletronica-digital/tree/v2.0)

Revisão acadêmica canônica de 4 bits, com placa THT de quatro camadas de 130 × 100 mm. Consulte a tag para o esquema, o firmware e os arquivos de fabricação correspondentes. [Documentação acadêmica](docs/README.md#revisão-acadêmica--projeto-de-4-bits)
