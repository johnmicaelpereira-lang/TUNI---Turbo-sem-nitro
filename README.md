# Projeto Integrador — Carrinho Robotizado

---

## 👥 Equipe e Identificação

- **Nome da equipe:** TUNI - Turbo Sem Nitro
- **Número do carro:** 11
- **Turma:** Meca3V
- **Professor técnico / Orientador:** Jefferson Doolan

### Integrantes e Áreas de Atuação

- **Letícia Gabrielle** (Piloto e calibração): Testes de dirigibilidade, calibração, operação de pistas, câmera e suporte.
- **Emili Emanuele** (Mecânica): Projeto estrutural do chassi, tração, direção, fixações mecânicas e montagem.
- **Luiz Carlos** (Projeto e documentação): Arquitetura geral, desenhos técnicos, organização da documentação do GitHub e testes de comunicação.
- **Andrielle Rayllany** (Eletrônica e integração elétrica): Sistema de alimentação, driver de motor, esquemático elétrico e integração da eletrônica.
- **John Micael** (Software e controle): Firmware do ESP32, recepção de comandos JSON via MQTT, automação e controle dos motores.

> *Nota: As áreas indicam as responsabilidades principais, mas as atividades e entregas são integradas entre os membros.*

---

## 🔗 Links Principais

- **Cronograma e Planejamento Semanal:** [PLANEJAMENTO.md](PLANEJAMENTO.md)
- **Registro de Progresso Semanal:** [PROGRESSO.md](PROGRESSO.md)
- **Eletrônica (pinagem e ligações):** [docs/eletronica/pinagem_e_ligacoes.md](docs/eletronica/pinagem_e_ligacoes.md)
- **Mecânica:** [docs/mecanica/mecanica.md](docs/mecanica/mecanica.md) e [desenho técnico](docs/mecanica/desenho_tecnico_chassi.pdf)
- **Firmware:** [docs/software/carrinho_tuni.ino](docs/software/carrinho_tuni.ino)
- **Testes:** [docs/testes/testes.md](docs/testes/testes.md)

---

## 1. 🎯 Objetivo do Projeto

Desenvolver um veículo robotizado terrestre de pequena escala para participação na **Competição de Carrinhos do Projeto Integrador**. O veículo deve percorrer a pista oficial respeitando os requisitos técnicos do regulamento (máximo de 300 mm x 200 mm, ao menos uma câmera embarcada) e responder aos comandos da interface de controle disponibilizada pela organização.

---

## 2. 💡 Visão Geral da Solução (situação em 17/12/2026)

| Item | Situação atual | Observações |
| --- | --- | --- |
| Carro | Carro comercial com carroceria, adaptado, de 250 mm x 110 mm (dentro do limite de 300 x 200 mm) | Substituiu o chassi 2WD usado nos primeiros testes; a carroceria foi cortada para retirar as peças originais e abrir espaço para a eletrônica |
| Projeto mecânico | Desenho técnico ABNT com 4 vistas e chassi aberto (ESP32, bateria e ponte H) | [desenho_tecnico_chassi.pdf](docs/mecanica/desenho_tecnico_chassi.pdf) |
| Tração e direção | 1 motor DC traseiro para tração e 1 motor DC dianteiro para a direção, com mola de retorno ao centro | Sem servo de direção |
| Microcontrolador | ESP32 | Firmware em Arduino/C++ |
| Driver de motores | Ponte H L298N | Capacidade de corrente ainda a medir sob carga |
| Alimentação | Bateria do kit (2 células Li-ion 3,7 V): positivo passando pela chave liga/desliga até a entrada de 12 V da L298N; o 5 V da L298N alimenta o VIN do ESP32 | Fios da bateria encurtados, soldados e isolados por orientação do professor |
| Liga/desliga | Botão grande na traseira do carro, encaixado em um recorte da carroceria e fixado com cola quente | Em destaque no desenho técnico |
| Controle | Volante físico publica JSON; ESP32 recebe via MQTT | MQTT é o protocolo adotado em todo o projeto |
| Rede | Wi-Fi `ProjetoIntegrador` com broker MQTT local em 192.168.0.101 | Roteador novo do projeto integrador |
| Câmera | Smartphone Android encaixado em um recorte da carroceria, do tamanho do aparelho | Ficou firme, sem precisar de abraçadeiras |
| Iluminação | 4 LEDs ligados em série: 2 faróis na frente e 2 luzes vermelhas atrás | A fumaça e o som originais do carro não foram aproveitados |
| Montagem eletrônica | ESP32, L298N e bateria ligados por fios, com solda e isolamento nas emendas | PCB própria não foi adotada na montagem final |

---

## 3. 📐 Arquitetura Geral do Sistema

```
Volante físico
      |
      | MQTT (broker local 192.168.0.101, tópico dados_volante, JSON)
      v
ESP32 (Wi-Fi ProjetoIntegrador, firmware de controle)
      |
      +--> Ponte H L298N --> Motor de tração (traseiro) + Motor de direção (dianteiro)
```

**Vídeo:** smartphone Android embarcado, encaixado na carroceria.

---

## 4. 🧱 Detalhamento dos Subsistemas

### Mecânica

- **Estrutura:** carro comercial com carroceria de 250 x 110 mm. A carroceria foi cortada para retirar as baterias e peças originais; ESP32, bateria e ponte H ficam no chassi aberto.
- **Tração:** motor DC com redução no eixo traseiro.
- **Direção:** motor DC dianteiro com mola, que volta ao centro quando o motor é desligado.
- **Suporte do celular:** recorte na carroceria do tamanho do aparelho, onde o celular encaixa com firmeza.
- **Projeto (desenho técnico):** comprimento 250 mm, largura 110 mm, pneu Ø 34 mm; ESP32 de 51,5 x 28 mm, bateria de 65 mm e ponte H de 43 mm.
- Detalhes em [docs/mecanica/mecanica.md](docs/mecanica/mecanica.md).

### Elétrica e Eletrônica

- **Pinagem (ESP32 → L298N):**

| Função | ESP32 | L298N |
| --- | --- | --- |
| Motor de tração — PWM | GPIO 5 | ENA |
| Motor de tração — sentido | GPIO 19 / 18 | IN1 / IN2 |
| Motor de direção — liga/desliga | GPIO 23 | ENB |
| Motor de direção — sentido | GPIO 21 / 22 | IN3 / IN4 |

- Detalhes em [docs/eletronica/pinagem_e_ligacoes.md](docs/eletronica/pinagem_e_ligacoes.md).

### Software e Controle

- **Firmware:** Arduino/C++ para ESP32, com as bibliotecas `WiFi`, `PubSubClient` e `ArduinoJson` ([código](docs/software/carrinho_tuni.ino)). A senha do Wi-Fi não é publicada no repositório.
- **Módulos:**
  * conexão Wi-Fi e reconexão automática ao broker MQTT;
  * *callback* que lê o JSON direto do buffer (sem `String`);
  * **escala do volante:** o sensor do volante envia cerca de 0,160 em 90°, então o firmware divide o valor por 0,160 para obter -1,0 a 1,0;
  * **tração:** acelerador (-1,0 a 1,0) convertido em PWM, com zona morta de 5% e PWM mínimo de 60 para vencer o atrito;
  * **direção:** motor liga ou desliga conforme o volante, com zona morta de 35% (evita virar sozinho ao pisar no pedal); ao soltar, a mola centraliza;
  * **constantes de inversão** (`INVERTER_TRACAO` e `INVERTER_DIRECAO`) para corrigir o sentido dos motores sem mexer na fiação;
  * **parada de segurança:** sem comando por 500 ms, todos os motores param.
- **Otimizações de latência:** `WiFi.setSleep(false)` (rádio sempre ativo) e `setNoDelay(true)` (sem espera do algoritmo de Nagle no TCP).
- **Identificação:** o carro é o número 11 (`CAR_ID = 11`) e ignora mensagens destinadas a outros carros.

---

## 5. 🛒 Lista de Materiais e Componentes

- **ESP32:** 1 unidade | Origem: Kit da Organização | Situação: Em uso
- **Motores DC com Redução (tração e direção):** 2 unidades | Origem: Kit da Organização / Equipe | Situação: Em uso
- **Driver de Motor (Ponte H L298N):** 1 unidade | Origem: Kit da Organização / Equipe | Situação: Em uso
- **Carro comercial com carroceria e rodas:** 1 unidade | Origem: Equipe | Situação: Em uso
- **Bateria (2 células Li-ion 3,7 V):** conforme o kit | Origem: Organização | Situação: Em uso
- **Smartphone Android (câmera):** 1 unidade | Origem: Equipe | Situação: Encaixado na carroceria
- **Botão liga/desliga grande:** 1 unidade | Origem: Equipe | Situação: Instalado na traseira
- **LEDs (2 brancos de farol e 2 vermelhos traseiros):** 4 unidades, em série | Origem: Equipe | Situação: Em uso

---

## 6. 📡 Protocolos de Comunicação

### Comandos (MQTT — protocolo adotado em todo o projeto)

- **Rede Wi-Fi:** `ProjetoIntegrador`
- **Broker:** `192.168.0.101`, porta 1883
- **Tópico:** `dados_volante`
- **Pacote:**

```
{ "car_id": 11, "volante": 0.0, "acelerador": 0.0, "habilitado": true }
```

`volante`: -1,0 (esquerda) a 1,0 (direita), já na escala do sensor (o firmware divide por 0,160). `acelerador`: -1,0 (ré) a 1,0 (frente). `car_id` (opcional): o carro só obedece pacotes com o seu número, ou sem número. `habilitado` (opcional, true/false): liga/desliga os motores.

---

## 7. 🧪 Registros de Testes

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

Os testes 4 a 7 foram feitos com o chassi 2WD anterior (tração diferencial). Pendente: corrente dos motores sob carga e temperatura da L298N. Detalhes em [docs/testes/testes.md](docs/testes/testes.md).

---

## 8. 📋 Planejado x Realizado

O comparativo semana a semana está no [PROGRESSO.md](PROGRESSO.md), e o cronograma final, com a situação de cada etapa, no [PLANEJAMENTO.md](PLANEJAMENTO.md).

**Resumo:** repositório, documentação, firmware MQTT, integração volante + carrinho, parada de segurança, rede local do projeto, carro novo com carroceria, câmera (celular encaixado), botão liga/desliga, iluminação e desenho técnico foram concluídos. Ficaram de fora a PCB própria, a telemetria publicada pelo ESP32 e a fumaça e o som do carro.

---

## 9. 🔁 Decisões Técnicas e Mudanças de Rumo

| Data | Decisão | Motivo |
| --- | --- | --- |
| Semana 1 | ESP32 como unidade central | Simplicidade e domínio da equipe |
| Semana 2 | Adotar MQTT para os comandos | Permitiu testar o firmware desde cedo e funcionou ponta a ponta (volante → broker → ESP32) |
| Semana 2 | PWM mínimo para arranque (valor final no firmware: 60) | A queda de tensão na L298N impedia o arranque em PWM baixo |
| 09/10 | JSON com `volante` e `acelerador` em float (-1,0 a 1,0) | Facilita a escala dos comandos |
| 09/10 | Planejar carcaça fechada | Orientador apontou fios e protoboard expostos |
| 15/10 | Otimizar latência (`setSleep(false)`, `setNoDelay(true)`, leitura direta do JSON) | Controle apresentava travamentos |
| 17/10 | MQTT confirmado como protocolo final de comunicação do projeto | Já validado ponta a ponta; evita retrabalho |
| Etapa 2 | Descartar o primeiro carrinho e comprar um carro novo com carroceria | O primeiro era pequeno demais: não cabiam as baterias nem a eletrônica |
| Etapa 2 | Descartar a câmera Wi-Fi com suporte e usar o celular como câmera | A câmera não pôde ser configurada |
| Etapa 2 | Suporte do celular em recorte da carroceria, do tamanho do aparelho | Ficou firme, sem precisar de abraçadeiras (fixação por placa e abraçadeiras foi descartada) |
| Etapa 2 | Encurtar os fios da bateria, com solda e isolamento | Orientação do professor |
| Etapa 2 | Botão liga/desliga grande na traseira, colado com cola quente | Acesso fácil e acabamento limpo |
| Etapa 2 | 4 LEDs em série: 2 faróis na frente e 2 luzes vermelhas atrás | O LED traseiro original queimou |
| Etapa 2 | Não aproveitar a fumaça e o som originais do carro | A fumaça deixou de funcionar e não houve tempo de instalar o som |
| 11/2026 | Escala do volante (0,160 em 90°) e constantes de inversão no firmware | O volante envia valores pequenos e o carro respondia ao contrário |
| 09/12 | Broker MQTT local (192.168.0.101) na rede `ProjetoIntegrador` | Rede do roteador novo do projeto integrador; o broker público tem latência variável |

---

## 10. ⚠️ Pendências e Limitações

1. PCB própria não foi confeccionada: a eletrônica ficou com fios soldados e isolados.
2. Telemetria publicada pelo ESP32 não foi implementada no firmware final (o carro apenas recebe comandos).
3. Fumaça e som originais do carro não funcionam.
4. Medir corrente e temperatura da L298N sob carga.
5. Tensão do regulador de 5 V da L298N em operação ainda precisa ser medida com a bateria descarregada.
6. Dependência da rede `ProjetoIntegrador` e do broker local: se o broker cair, o carro para (parada de segurança em 500 ms).

---

## 11. 📁 Estrutura do Repositório

```
/
├── README.md
├── PLANEJAMENTO.md
├── PROGRESSO.md
├── .gitignore
└── docs/
    ├── software/     # carrinho_tuni.ino
    ├── mecanica/     # mecanica.md e desenho_tecnico_chassi.pdf
    ├── eletronica/   # pinagem_e_ligacoes.md
    └── testes/       # testes.md
```