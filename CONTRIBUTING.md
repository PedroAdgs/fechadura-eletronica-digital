# Contribuições

Abra uma branch a partir da `main` atualizada. Registre no pull request o comportamento alterado, os arquivos afetados e os comandos usados para verificá-lo. Para reproduzir um problema, indique a revisão, a versão das ferramentas e os valores de entrada ou o trecho de log correspondente.

- Mudanças de interface começam pelo [contrato de sinais](docs/especificacao.md). Verifique o efeito no KiCad, no firmware, no VHDL e no Logisim.
- Mudanças de placa atualizam a [BOM](docs/bom-pcb.csv), as [interconexões](docs/interconexoes.csv) e as instruções de [montagem](docs/montagem.md) quando houver mudança de peças ou pinos.
- Inclua as verificações pertinentes do [guia de desenvolvimento](docs/desenvolvimento.md). Registre as condições e resultados dos ensaios físicos que realizar.
- Mantenha as saídas do Make em `build/`. Os Gerbers e a furação distribuídos pertencem à release que identifica as fontes usadas para gerá-los.

## Publicação

Para preparar uma versão, execute as verificações no commit escolhido, gere os arquivos CAM a partir dele e registre as ferramentas, os resultados e as etapas de bancada pendentes. Crie uma tag anotada e publique as notas com a soma SHA-256 do pacote CAM. Use o estado de pré-release enquanto a entrega estiver em avaliação de engenharia. Consulte o [histórico](CHANGELOG.md) para acompanhar os marcos publicados.
