# Planejamento — Projeto Integrador

- **Nome da equipe:** TUNI - Turbo Sem Nitro
- **Número do carro:** 11
- **Turma:** Meca3V
- **Professor técnico / Orientador:** Jefferson Doolan

Este arquivo guarda o cronograma do projeto e a situação final de cada etapa. O registro semanal do que foi feito está em [PROGRESSO.md](PROGRESSO.md).

## Cronograma

| Semana / período | Marco / etapa | Objetivo da semana | Entregável verificável | Responsável(is) | Situação | Observações / justificativa |
| --- | --- | --- | --- | --- | --- | --- |
| 16/09 a 22/09 | Início do planejamento | Estruturar repositório no GitHub com as pastas docs/software/, docs/mecanica/ e docs/eletronica | Repositório no GitHub criado e cronograma configurado | Todos | Concluído | Repositório, README, PLANEJAMENTO e PROGRESSO criados; solicitação de materiais enviada à COLAB |
| 23/09 a 29/09 | Relatório de Progresso | Desenvolver a programação de controle via JSON e realizar testes da câmera | Relatório de Progresso; script funcional de controle JSON e módulo da câmera | John, Letícia | Parcial | Controle por JSON/MQTT concluído; testes da câmera reprogramados para a Etapa 2 |
| 30/09 a 06/10 | Mapeamento Elétrico | Desenhar o esquemático elétrico inicial da PCB e realizar testes de telemetria via MQTT | Esquemáticos salvos em docs/eletronica/ e logs de teste em docs/software/ | Andrielle, Luiz Carlos, Emili | Parcial | Esquemático básico de ligações feito em 17/10; telemetria não implementada; MQTT validado para comandos |
| 07/10 a 13/10 | Preparação para Avaliação 01 | Realizar integração preliminar dos componentes em bancada e consolidar a documentação | Protótipo funcional em bancada e documentação da Etapa 01 pronta | Todos | Concluído | Teste integrado volante + carrinho em 09/10 |
| 14/10 a 20/10 | Avaliação da Etapa 01 — 16/10 | Apresentar os resultados da Etapa 01 e mapear correções a partir do feedback | Demonstração técnica realizada e comparação "planejado vs. realizado" no PROGRESSO.md | Todos | Concluído | Firmware otimizado (15/10) e pilotagem testada em 16/10; orientador pediu ocultar a fiação |
| 21/10 a 27/10 | Confecção da PCB e Protocolos | Confeccionar/rotear a placa PCB e configurar comunicação sem fio via WiFi (MQTT) | Arquivos Gerber salvos em docs/eletronica/ e comunicação sem fio validada | Andrielle, John, Luiz e Emilli | Parcial | Comunicação sem fio por MQTT validada; PCB não foi confeccionada |
| 28/10 a 03/11 | Integração de Sistemas | Confeccionar e soldar a placa PCB própria e organizar a fiação principal do veículo | Placa PCB física funcional e circuito montado no chassi | Andrielle, Emili, Letícia | Parcial | Sem PCB; fiação organizada, com fios encurtados, soldados e isolados |
| 04/11 a 10/11 | Avaliação 01 da Etapa 02 — 10/11 | Integrar o controle com a PCB e apresentar o progresso na Avaliação 01 da Etapa 02 | Avaliação 2 entregue; PCB montada e comunicação homologada | Todos | Não realizada | O orientador não marcou a orientação nem a avaliação, e a equipe não fez entrega nessa data; o tempo foi usado para finalizar o carro |
| 11/11 a 17/11 | Montagem no Veículo | Instalar a PCB, câmera e atuadores no chassi físico do veículo | Veículo montado fisicamente com toda a eletrônica embarcada | Andrielle, Luiz Carlos, Emili | Concluído | Carro novo com carroceria; celular encaixado em recorte; botão liga/desliga na traseira; LEDs; sem PCB |
| 18/11 a 24/11 | Melhorias Contínuas: Testes de Pista | Executar testes dinâmicos de movimentação na pista e ajustar o streaming de vídeo | Relatórios e logs de testes em pista registrados em docs/testes/ | Todos | Parcial | Testes de escala do volante e sentido dos motores registrados em docs/testes/ |
| 25/11 a 01/12 | Ajustes e Calibração | Eliminar perdas de pacotes Wi-Fi/UDP, calibrar a tração e otimizar bateria | Firmware final otimizado com rotinas de segurança ativas | John, Andrielle | Concluído | Firmware final com parada de segurança (500 ms), zona morta do volante, escala do volante e inversões; a calibração da tração diferencial deixou de se aplicar, pois o carro usa motor de direção |
| 02/12 a 08/12 | Validação do Veículo e Polimento | Realizar o checklist final de validação e dar acabamento estético/estrutural no protótipo | Checklist técnico aprovado e veículo totalmente pronto para homologação | Todos | Parcial | Acabamento com LEDs, botão traseiro e fiação organizada; fumaça e som do carro não funcionaram |
| 09/12 a 15/12 | Treino oficial e homologação — 15/12 | Submeter o veículo à inspeção do treino oficial e obter a homologação final | Veículo homologado na verificação técnica do evento | Todos | Parcial | Firmware atualizado para o roteador novo (rede ProjetoIntegrador, broker 192.168.0.101) em 09/12 |
| 16/12 a 18/12 | Competição final — 18/12 | Participar das baterias da Competição Final e encerrar o repositório/projeto | Participação concluída e repositório/documentação finalizados | Todos | Em andamento | Desenho técnico final em 17/12 e documentação do repositório atualizada; competição em 18/12 |

## Alterações do cronograma e justificativas

1. **Protocolo de comandos:** o plano inicial previa UDP para os comandos e MQTT para telemetria. Em 17/10 o MQTT passou a ser o protocolo final de comandos, por já estar validado ponta a ponta.
2. **Câmera e suporte do smartphone:** os testes de vídeo foram reprogramados para a Etapa 2. Na montagem final, o celular foi encaixado em um recorte da carroceria, depois que a câmera Wi-Fi com suporte não pôde ser configurada.
3. **PCB própria:** o esquemático básico ficou pronto, mas a placa não foi confeccionada; a eletrônica foi montada com fios soldados e isolados.
4. **Chassi:** em 09/10 o orientador pediu ocultar fios e protoboard, e a solução prevista foi uma carcaça fechada. Em 15/10 a equipe manteve o chassi 2WD para a revisão da Etapa 1. Na Etapa 2, o primeiro carrinho foi descartado por ser pequeno demais e foi comprado um carro novo com carroceria.
5. **Tração e direção:** o conceito inicial era tração diferencial com dois motores. O carro final usa um motor de tração e um motor de direção com mola, por isso a calibração diferencial deixou de se aplicar.
6. **Rede:** em 09/12 a equipe migrou para a rede `ProjetoIntegrador` e o broker local 192.168.0.101, no lugar do broker público.