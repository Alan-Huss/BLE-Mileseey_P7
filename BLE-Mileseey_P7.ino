/***********************************************************************
 * Projeto: Leitura de Trena Laser Mileseey P7 via Bluetooth LE
 * Plataforma: ESP32-C6 (Arduino Framework)
 *
 * Descrição:
 * Este código conecta o ESP32-C6 a uma trena laser Mileseey P7 via BLE,
 * escuta notificações (NOTIFY) do serviço proprietário da trena e
 * decodifica a distância medida, que é enviada em formato ASCII.
 *
 * A trena NÃO permite disparar a medição remotamente via BLE.
 * A medição é iniciada apenas pelo botão físico da trena.
 *
 * Protocolo identificado:
 *  - Serviço BLE: 0000ffb0-0000-1000-8000-00805f9b34fb
 *  - Characteristic BLE: 0000ffb2-0000-1000-8000-00805f9b34fb
 *  - Modo: NOTIFY
 *  - Formato do dado: "X.XXXm\r\n\0" (ASCII)
 *
 * Exemplo de payload recebido (HEX):
 *  31 2E 37 39 36 6D 0D 0A 00
 *
 * Que corresponde a:
 *  "1.796m\r\n"
 *
 ***********************************************************************/

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEClient.h>
#include <BLERemoteCharacteristic.h>

/* ================================================================
 * CONFIGURAÇÃO
 * ================================================================ */

// Endereço MAC da trena Mileseey P7 (obtido via scan BLE)
static BLEAddress laserAddress("b0:d2:78:29:81:d4");

/* ================================================================
 * VARIÁVEIS GLOBAIS
 * ================================================================ */

// Cliente BLE responsável pela conexão
BLEClient* pClient = nullptr;

// Characteristic BLE que envia as medições (NOTIFY)
BLERemoteCharacteristic* notifyChar = nullptr;

// Buffer para reconstrução da string recebida via BLE
// Necessário porque pacotes BLE podem chegar fragmentados
String rxBuffer = "";

/* ================================================================
 * CALLBACK DE NOTIFICAÇÃO BLE
 * ================================================================ */

/**
 * @brief Callback executado sempre que a trena envia dados via NOTIFY
 *
 * @param chr       Ponteiro para a characteristic que gerou o evento
 * @param data      Buffer de dados recebidos
 * @param length    Tamanho do buffer recebido
 * @param isNotify  Indica se o evento é NOTIFY (true)
 *
 * Funcionamento:
 * - Os dados chegam em ASCII, caractere por caractere
 * - A mensagem completa termina com '\n'
 * - O buffer rxBuffer acumula os dados até o fim da linha
 * - Ao final, a distância é convertida para float (metros)
 */
void notifyCallback(
  BLERemoteCharacteristic* chr,
  uint8_t* data,
  size_t length,
  bool isNotify
) {
  for (size_t i = 0; i < length; i++) {

    char c = (char)data[i];

    // Ignora byte nulo (fim de string em C)
    if (c == '\0') continue;

    // Acumula caracteres no buffer
    rxBuffer += c;

    // '\n' indica fim da mensagem enviada pela trena
    if (c == '\n') {

      // Remove caracteres de controle (\r, \n, espaços)
      rxBuffer.trim();

      // Confirma se a string termina com unidade em metros ('m')
      if (rxBuffer.endsWith("m")) {

        // Remove o 'm' final
        String valor = rxBuffer.substring(0, rxBuffer.length() - 1);

        // Converte string para float
        float distancia_m = valor.toFloat();

        // Exibe a distância no monitor serial
        Serial.print("Distância (m): ");
        Serial.println(distancia_m, 3);
      }

      // Limpa buffer para próxima leitura
      rxBuffer = "";
    }
  }
}

/* ================================================================
 * SETUP
 * ================================================================ */

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Inicializando BLE...");

  // Inicializa a stack BLE do ESP32
  BLEDevice::init("ESP32-C6-Mileseey");

  // Cria o cliente BLE
  pClient = BLEDevice::createClient();

  Serial.println("Conectando à trena...");
  if (!pClient->connect(laserAddress)) {
    Serial.println("Falha ao conectar");
    return;
  }

  Serial.println("Conectado");

  // Obtém o serviço proprietário da Mileseey
  BLERemoteService* service =
    pClient->getService(BLEUUID("0000ffb0-0000-1000-8000-00805f9b34fb"));

  if (!service) {
    Serial.println("Serviço ffb0 não encontrado");
    return;
  }

  // Obtém a characteristic que transmite a distância medida
  notifyChar =
    service->getCharacteristic(BLEUUID("0000ffb2-0000-1000-8000-00805f9b34fb"));

  if (!notifyChar) {
    Serial.println("Characteristic ffb2 não encontrada");
    return;
  }

  // Registra o callback para receber notificações
  if (notifyChar->canNotify()) {
    notifyChar->registerForNotify(notifyCallback);
    Serial.println("NOTIFY ativado (ffb2)");
  }
}

/* ================================================================
 * LOOP
 * ================================================================ */

/**
 * O loop não precisa executar nenhuma lógica adicional.
 * A recepção dos dados ocorre de forma assíncrona via callback BLE.
 */
void loop() {
  delay(1000);
}
