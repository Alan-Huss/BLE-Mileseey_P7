# Leitura da Trena Laser Mileseey P7 via BLE (ESP32-C6)

## Visão geral
Este projeto demonstra como conectar um **ESP32-C6** a uma **trena laser Mileseey P7** utilizando **Bluetooth Low Energy (BLE)**, receber as medições transmitidas pela trena e convertê-las em valores numéricos utilizáveis.

A Mileseey P7 **não permite disparar a medição remotamente via BLE**. O Bluetooth é utilizado apenas para **transmitir o resultado** após o acionamento do botão físico da trena.

---

## Funcionamento geral
1. O ESP32-C6 inicializa a pilha BLE.
2. Conecta-se à trena usando o **endereço MAC**.
3. Acessa o **serviço BLE proprietário** da Mileseey.
4. Registra um **callback de NOTIFY**.
5. Recebe a distância em formato **ASCII**.
6. Converte o valor para `float` (metros) e imprime no Serial Monitor.

---

## Protocolo BLE identificado
- **Serviço:** `0000ffb0-0000-1000-8000-00805f9b34fb`
- **Characteristic:** `0000ffb2-0000-1000-8000-00805f9b34fb`
- **Modo:** NOTIFY
- **Formato do dado:** `"X.XXXm\r\n\0"`

---

## Estrutura do código
O código é dividido em:
- Configuração BLE
- Conexão com a trena
- Callback de recepção de dados
- Conversão ASCII → float

---

## Limitações
- Não é possível iniciar medições via BLE
- Comunicação somente passiva (leitura)
- Pacotes BLE podem chegar fragmentados

---

## Conclusão
A solução permite integrar a trena Mileseey P7 a sistemas embarcados de forma simples e confiável, sem dependência do aplicativo oficial.
