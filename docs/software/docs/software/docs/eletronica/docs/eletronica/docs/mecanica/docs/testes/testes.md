# Registros de Testes

| # | Data | Teste | Procedimento | Resultado | Ação |
| --- | --- | --- | --- | --- | --- |
| 1 | 17/09 | Energização do ESP32 | Alimentação regulada em bancada | Iniciou sem variações de tensão | Implementar firmware |
| 2 | 17/09 | Motores DC | Sinal direto nos 2 motores do kit | Giram nos dois sentidos | Medir corrente sob carga |
| 3 | 25/09 | Callback MQTT | Mensagens MQTT manuais ao ESP32 | Pacotes recebidos e impressos no Monitor Serial | Testar motores |
| 4 | 28/09 | Motores em bancada | Acionamento sem carga | Avanço, ré e giro diferencial corretos | Integrar com o volante |
| 5 | 03/10 | Transmissão do volante | Monitoramento dos pacotes no broker | Entrega regular, sem quedas | Testar com o carrinho |
| 6 | 09/10 | Volante + carrinho no chão | Pilotagem real com o JSON final | Carrinho respondeu aos comandos de curva e aceleração | Orientador pediu ocultar a fiação |
| 7 | 16/10 | Pilotagem após otimização | Pilotagem livre com o volante, após ajustes de firmware (informal, sem medição) | Resposta mais fluida, com menos travamentos | Medir latência com método objetivo |
| 8 | 11/2026 | Escala do volante | Leitura do valor enviado pelo volante girado até 90° | Sensor envia cerca de 0,160 em 90° | Firmware divide por 0,160 para chegar a ±1,0 |
| 9 | 11/2026 | Sentido dos motores no carro com motor de direção | Pilotagem com o firmware inicial | Frente/ré e esquerda/direita saíam ao contrário | Constantes `INVERTER_TRACAO` e `INVERTER_DIRECAO` em `true` |

Os testes 4 a 7 foram feitos com o chassi 2WD anterior (tração diferencial).

## Pendentes
- Corrente dos motores sob carga.
- Temperatura da L298N.
- Medição objetiva da latência.
- Tensão do regulador de 5 V da L298N em operação, com a bateria descarregada.