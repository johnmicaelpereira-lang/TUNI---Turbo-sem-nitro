# Eletrônica — Pinagem e Ligações

## Componentes
- ESP32 (DevKit)
- Ponte H L298N
- Motor DC de tração (traseiro) e motor DC de direção (dianteiro, com mola de retorno)
- Bateria do kit (2 células Li-ion 3,7 V) com botão liga/desliga grande na traseira
- 4 LEDs em série: 2 faróis na frente e 2 luzes vermelhas atrás

## Pinagem validada (ESP32 → L298N)

| Função | ESP32 | L298N |
| --- | --- | --- |
| Tração — PWM (velocidade) | GPIO 5 | ENA |
| Tração — sentido | GPIO 19 | IN1 |
| Tração — sentido | GPIO 18 | IN2 |
| Direção — liga/desliga | GPIO 23 | ENB |
| Direção — sentido | GPIO 21 | IN3 |
| Direção — sentido | GPIO 22 | IN4 |

## Alimentação
- Positivo da bateria → botão liga/desliga → entrada de 12 V da L298N.
- Negativo da bateria → GND da L298N, ligado também ao GND do ESP32.
- Pino 5 V da L298N → VIN do ESP32.
- Os fios da bateria foram encurtados, soldados e isolados, por orientação do professor.

## Observações
- A tração usa PWM (aceleração proporcional ao pedal, com PWM mínimo de 60). A direção liga ou desliga na força máxima, e a mola centraliza a roda quando o motor é desligado.
- Se um motor girar ao contrário, altere `INVERTER_TRACAO` ou `INVERTER_DIRECAO` no firmware, sem mexer na fiação. No carro final as duas estão em `true`.
- O GPIO 5 é um pino de boot do ESP32. Se a gravação do código falhar, desconecte o fio do ENA durante o upload e religue depois.
- Medir a tensão do regulador de 5 V da L298N em operação, com a bateria descarregada, continua pendente.