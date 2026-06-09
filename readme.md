# AstroStep Energy - Sistema de Energy Harvesting para Trajes Espaciais

## 1. Descrição do Problema
Em missões de exploração extraveicular (EVA), a autonomia energética é um fator crítico de segurança. Atualmente, o sistema **PLSS (Portable Life Support System)** depende exclusivamente de baterias internas. O projeto **AstroStep Energy** visa suplementar essa fonte através da colheita de energia mecânica gerada pelas pisadas dos astronautas, convertendo desperdício físico em recurso elétrico vital.

## 2. Solução Tecnológica
O sistema utiliza transdutores piezoelétricos embutidos no solado das botas. A energia gerada (AC) é tratada por uma **ponte retificadora de diodos** e armazenada em um **capacitor**, permitindo que um Arduino Uno realize a telemetria e o gerenciamento da carga em tempo real.

## 3. Detalhes de Hardware
O protótipo utiliza os seguintes componentes para garantir a redundância e o monitoramento local:
- **Arduino Uno R3:** Unidade de processamento central.
- **LCD 16x2 I2C:** Interface de telemetria local (exibição de carga e status).
- **2 Potenciômetros:** Simulação dos sensores de pressão (Bota Esquerda/Direita).
- **Micro Servo Motor:** Atuador autônomo para gerenciamento de fluxo de carga.
- **Buzzer e LED:** Sistema de alerta visual e sonoro para eventos críticos.

## 4. Requisitos de Software (Missão Crítica)
O código foi desenvolvido seguindo padrões rigorosos de estabilidade:
- **Temporização Não-Bloqueante:** Uso de `millis()` para garantir que o sistema nunca congele.
- **Validação de Dados:** Tratamento de leituras inválidas para evitar falhas de sistema.
- **Registro de Erros:** Implementação de log em memória não-volátil (**EEPROM**) para diagnóstico pós-missão.

## 5. Instruções de Operação
1. **Monitoramento:** Acompanhe a geração de energia em tempo real pelo display LCD.
2. **Atuação:** O servo motor mudará de posição automaticamente ao atingir o limiar de carga configurado.
3. **Diagnóstico:** Ao iniciar o dispositivo via USB, o log de erros históricos será exibido no terminal serial.

## 6. Simulação
Acesse o ambiente de testes para validar a lógica de atuação e telemetria:
- **Link para Simulação:** https://www.tinkercad.com/things/anYojuVs3b7-copy-of-cp3mediamovel/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fcircuits
