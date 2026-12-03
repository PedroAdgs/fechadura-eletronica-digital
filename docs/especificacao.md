# Especificação da Proposta 1

O leitor óptico AS608 captura e busca a digital segundo o nível de segurança configurado no próprio módulo. A unidade deve atender ao perfil UART da ponte, documentado no manual de protocolo. O limiar do DIP é uma condição adicional da placa. O Nano converte a resposta UART em uma palavra paralela. A lógica de 5 V decide se essa palavra autoriza a abertura e aplica o estado dos contatos. O atuador de bancada é energizado para liberar.

| Sinal | Largura | Nível ou codificação |
|---|---:|---|
| ID | 4 | Índice da memória do leitor, bit 0 com peso 1. Preserva 0 a 15. Índices maiores usam o código reservado 15. Só 1 a 7 passam. |
| CONF | 4 | Pontuação de 16 bits do leitor convertida por `min(score, 255) >> 4`. Escala de projeto, sem interpretação percentual. |
| PAR | 1 | XOR dos quatro bits de ID. |
| VALID_SCAN | 1 | Alto por 3000 ms após busca com ACK íntegro, sucesso e campos completos, independentemente de ID e CONF. |
| THRESH | 4 | DIP em binário sem sinal. ON representa 1 e aterra o fio complementar NT correspondente no KiCad. |
| BTN_EXIT | 1 | Alto quando o botão interno fecha o contato. |
| DOOR_CLOSED | 1 | Alto quando o reed fecha com a porta alinhada. |
| TAMPER | 1 | Alto quando o contato de gabinete abre, inclusive por fio partido. |
| UNLOCK, ALARM | 1 cada | Comandos lógicos ativos em alto. UNLOCK é combinado com a janela física da bobina. ALARM comanda o buzzer. |
| PAR_ERR | 1 | Alto durante leitura com síndrome de paridade alta. |
| USER_N | 8 | Saída do HC138, ativa em zero no índice aprovado pela biometria. Todos em 1 quando A=0. Y0 fica em 1. |
| SEG | 7 | Alto acende. Ordem a, b, c, d, e, f, g, com a no bit 6. |

A ponte confere o ACK e reserva 1 ms para detectar um byte excedente imediatamente após o checksum. Em repouso, durante inicialização, após o pulso e em erro, a ponte mantém VALID_SCAN, ID, CONF e PAR baixos. Na publicação, escreve dados e paridade com VALID_SCAN=0, espera pelo menos 1 ms e sobe VALID_SCAN. Na retirada, desce VALID_SCAN e espera pelo menos 1 ms antes de zerar dados. Uma observação de dedo ausente rearma a captura após cada tentativa biométrica. Após falha de protocolo ou timeout a ponte retém a inibição até reiniciar o conjunto leitor e Nano. Durante o pulso já emitido, o quadro recebido permanece disponível até o prazo, mesmo que o leitor seja desligado nesse intervalo.

## Núcleo combinacional

```text
E_PAR  = ID3 xor ID2 xor ID1 xor ID0 xor PAR
PAR_ERR = VALID_SCAN and E_PAR
S      = CONF + (15 - THRESH) + 1             (5 bits, 1 a 31)
DIFF   = S[3:0]                               (CONF - THRESH) mod 16
CARRY  = S[4]                                 CONF >= THRESH
ID_OK  = (ID > 0) and not ID3
A      = VALID_SCAN and not E_PAR and ID_OK and CARRY
REQ    = A or BTN_EXIT
UNLOCK = REQ and DOOR_CLOSED and not TAMPER
ALARM  = TAMPER or not (REQ or DOOR_CLOSED)
```

O LED de usuário mostra A. A porta aberta ou o tamper podem impedir UNLOCK com esse LED aceso. O display é transparente com LE=0, LT=1 e BI=VALID_SCAN. Exibe o ID recebido mesmo se o núcleo rejeitar por paridade, score ou faixa. Para VALID_SCAN=0 ou ID=10–15 fica apagado. Segmentos do CD4511BE para IDs 0–9, em ordem abcdefg, são `1111110 0110000 1101101 1111001 0110011 1011011 0011111 1110000 1111111 1110011`.

O botão independe da ponte, mas está sujeito a porta fechada e tamper. Com porta aberta o alarme dispara assim que cessarem A e BTN_EXIT, mesmo após uma abertura legítima. A equação representa o estado atual, sem memória ou temporização do alarme. As tabelas se aplicam a níveis digitais estáveis. O DIP deve ser ajustado em repouso, com VALID_SCAN baixo e botão solto.

No esquemático, `COIL_DRIVE = UNLOCK and COIL_WINDOW`. A janela Schmitt limita o pulso da FEC-91 e rearma após tempo com UNLOCK baixo. O comando lógico pode permanecer alto com o botão mantido. A corrente da bobina cessa quando a janela expira, ou antes se UNLOCK cair. VHDL e Logisim representam o núcleo combinacional até UNLOCK. O tempo da janela depende dos componentes físicos. [Dimensionamento](dimensionamento.md)
