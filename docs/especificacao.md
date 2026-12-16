# Contrato de sinais · revisão 3.0

O leitor captura e busca a digital na sua própria memória. O Nano valida a resposta UART, converte os campos e publica o quadro. A lógica em 5 V compara a pontuação e verifica o ID, a paridade e os contatos. O atuador é energizado para liberar.

## Fluxo de sinais

```mermaid
flowchart LR
    leitor["Leitor biométrico"] <-->|UART| nano["Ponte Arduino Nano"]
    nano -->|"ID, CONF, PAR e VALID_SCAN"| logica["Núcleo de autorização em 5 V"]
    controles["DIP, botoeira, reed e tamper"] --> logica
    logica -->|"AUTH e indicação"| painel["LEDs e display"]
    logica -->|ALARM| buzzer["Buzzer"]
    logica -->|UNLOCK| janela["Janela e driver da bobina"]
    janela -->|COIL_DRIVE| bobina["Atuador em J7"]
```

O Logisim e o VHDL representam o núcleo e as indicações lógicas. A temporização de corrente em J7 pertence ao [estágio de potência](dimensionamento.md#janela-de-energização-de-j7).

## Contrato de sinais

| Sinal | Largura | Nível ou codificação |
|---|---:|---|
| ID | 12 | ID do usuário = página do leitor + 1. Pesos de 1 a 2048. IDs 1–4095 são válidos. Zero é reservado. D8–D11 fornecem ID0–ID3 e U13 fornece ID4–ID11. |
| CONF | 4 | Pontuação do leitor convertida por `min(score, 255) >> 4`, sem interpretação percentual. MSB com peso 8. |
| PAR | 1 | XOR dos 12 bits de ID. |
| VALID_SCAN | 1 | Alto por 3000 ms após busca com ACK íntegro, sucesso e página dentro da janela consultada. |
| THRESH | 4 | DIP binário sem sinal com MSB de peso 8. ON aterra o fio complementar NT e representa 1. |
| BTN_EXIT | 1 | Alto quando o botão interno fecha o contato. |
| DOOR_CLOSED | 1 | Alto quando o reed fecha com a porta alinhada. |
| TAMPER | 1 | Alto quando o contato de gabinete abre, inclusive por fio partido. |
| AUTH | 1 | Autorização biométrica anterior aos vetos de porta e gabinete. Acende D11. |
| UNLOCK, ALARM | 1 cada | Ativos em alto. UNLOCK é o comando lógico e ALARM comanda o buzzer. |
| COIL_WINDOW | 1 | Alto quando a janela permite energização. |
| COIL_DRIVE | 1 | Alto quando UNLOCK e COIL_WINDOW permitem condução do driver. |
| PAR_ERR | 1 | Alto durante leitura com síndrome de paridade alta. |
| USER_N | 8 | Saída indicativa do HC138 ativa em zero apenas para AUTH=1 e ID entre 1 e 7. Y0 permanece em 1. |
| SEG | 7 | Alto acende. Ordem a, b, c, d, e, f, g, com a no bit 6. |

## Interface do leitor e publicação

Perfil UART EF01, 57600 8N1, endereço FFFFFFFF e ACK de tamanho fixo conforme cada comando. Na partida a ponte lê a capacidade com ReadSysPara (0F). Uma capacidade zero inibe a ponte. A busca Search (04) parte da página 0 e consulta `min(capacidade, 4095)` posições. Uma página retornada fora da faixa inibe a ponte. Conte uma posição por digital cadastrada. Por exemplo, cadastrar dois dedos por pessoa consome duas posições. O [manual DFRobot](https://dfimg.dfrobot.com/nobody/wiki/f4fd9de3830b858d4c661a6f12acf305.pdf) documenta o perfil de comandos.

Durante a inicialização, R39 mantém VALID_SCAN baixo e R43 mantém U13 desabilitado. RN3 mantém os oito bits altos baixos, e RN1 mantém os quatro bits baixos e CONF baixos. R40–R42 definem SER, SRCLK e RCLK em zero. O Nano trava um byte zero antes de baixar ID_OE_N. SRCLR permanece em +5 V. A saída em cascata QH′ fica sem conexão.

| GPIO Nano | Pino A1 na PCB | Rede | Destino |
|---|---:|---|---|
| D6 | 9 | ID_SER | U13.14, dados |
| D7 | 10 | ID_CLOCK | U13.11, clock de deslocamento |
| D12 | 15 | ID_LATCH | U13.12, clock da trava de saída |
| A4 | 23 | ID_OE_N | U13.13, habilitação em zero |

O Nano desloca ID11 primeiro e ID4 por último. Na borda de subida de ID_LATCH, QA–QH recebem ID4–ID11 simultaneamente. A ponte escreve dados e paridade com VALID_SCAN baixo, espera pelo menos 1 ms e sobe VALID_SCAN. Na retirada, baixa VALID_SCAN, espera pelo menos 1 ms e zera o quadro. Nenhuma decisão de acesso é calculada pelo Nano.

A ponte aguarda 1 ms após o checksum para detectar byte excedente imediato. Dedo ausente rearma a captura. Falha de protocolo ou timeout retém a inibição até reiniciar leitor e Nano. O quadro de um pulso já emitido permanece disponível até o prazo, inclusive se o leitor perder alimentação durante o pulso.

## Núcleo combinacional

```text
E_PAR   = xor(ID[11:0]) xor PAR
PAR_ERR = VALID_SCAN and E_PAR
S       = CONF + (15 - THRESH) + 1              (5 bits)
DIFF    = S[3:0]                                (CONF - THRESH) mod 16
CARRY   = S[4]                                  CONF >= THRESH
ID_OK   = ID != 0
AUTH    = VALID_SCAN and not E_PAR and ID_OK and CARRY
REQ     = AUTH or BTN_EXIT
UNLOCK  = REQ and DOOR_CLOSED and not TAMPER
ALARM   = TAMPER or not (REQ or DOOR_CLOSED)
```

O carry do complemento de dois indica ausência de empréstimo. O DIP deve ser ajustado em repouso, com VALID_SCAN baixo e botão solto. O botão interno independe da ponte e continua sujeito a porta fechada e tamper. Com porta aberta, o alarme dispara assim que cessarem AUTH e BTN_EXIT, inclusive após abertura legítima.

O display CD4511BE mostra o quadro recebido quando VALID_SCAN=1 e ID=0–9, inclusive quando rejeitado pelo núcleo. Apaga nos demais IDs para evitar que um ID alto seja exibido como se fosse um usuário de um dígito. Segmentos de 0–9 em ordem abcdefg são `1111110 0110000 1101101 1111001 0110011 1011011 0011111 1110000 1111111 1110011`. A indicação de sucesso biométrico para qualquer ID autorizado está em D11.

O estágio de potência aplica `COIL_DRIVE = UNLOCK and COIL_WINDOW`. A janela Schmitt limita a corrente de J7, mesmo com o botão mantido, e rearma após tempo com UNLOCK baixo. VHDL e Logisim modelam o núcleo até UNLOCK. [Dimensionamento elétrico](dimensionamento.md)
