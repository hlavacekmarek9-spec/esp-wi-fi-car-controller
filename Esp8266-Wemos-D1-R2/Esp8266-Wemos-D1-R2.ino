// en: Install "WebSockets" by Markus Sattler via Arduino IDE Library Manager. ESP8266WiFi.h comes pre-installed with ESP8266 board package, no setup needed.
// tr: Arduino IDE Kütüphane Yöneticisi'nden Markus Sattler'ın "WebSockets" kütüphanesini kurun. ESP8266WiFi.h, ESP8266 board paketi ile önceden yüklü gelir, kurulum gerekmez.
// es: Instale "WebSockets" de Markus Sattler desde el Gestor de Librerías de Arduino IDE. ESP8266WiFi.h viene preinstalada con el paquete ESP8266, no requiere configuración.
// pt-PT: Instale "WebSockets" de Markus Sattler pelo Gestor de Bibliotecas do Arduino IDE. ESP8266WiFi.h vem pré-instalada com o pacote ESP8266, não requer configuração.
// pt-BR: Instale "WebSockets" de Markus Sattler pelo Gerenciador de Bibliotecas do Arduino IDE. ESP8266WiFi.h vem pré-instalada com o pacote ESP8266, não requer configuração.
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>

// en: Enter your WiFi network name (SSID) and password in the fields below.
// tr: Aşağıdaki alanlara WiFi ağ adınızı (SSID) ve şifrenizi giriniz.
// es: Introduzca el nombre de su red WiFi (SSID) y la contraseña en los campos a continuación.
// pt-PT: Introduza o nome da sua rede WiFi (SSID) e a palavra-passe nos campos abaixo.
// pt-BR: Digite o nome da sua rede WiFi (SSID) e a senha nos campos abaixo.
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

unsigned long lastCommandTime = 0;
const unsigned long TIMEOUT = 500;
bool isStopped = false;

// en: WebSocket port is set to 81. The same port must be entered in the app. If you change it, update the app as well.
// tr: WebSocket portu 81 olarak ayarlanmıştır. Aynı port uygulamaya da girilmelidir. Değiştirirseniz uygulamayı da güncelleyin.
// es: El puerto WebSocket está configurado en 81. El mismo puerto debe introducirse en la app. Si lo cambia, actualícelo también en la app.
// pt-PT: A porta WebSocket está definida como 81. A mesma porta deve ser introduzida na app. Se a alterar, atualize também na app.
// pt-BR: A porta WebSocket está definida como 81. A mesma porta deve ser inserida no app. Se alterá-la, atualize também no app.
WebSocketsServer webSocket = WebSocketsServer(81);

// en: Channel A = RIGHT motor (ENA_RIGHT, IN1_RIGHT, IN2_RIGHT) | Channel B = LEFT motor (ENB_LEFT, IN3_LEFT, IN4_LEFT). If motors spin in wrong direction, swap IN1/IN2 or IN3/IN4 connections.
// tr: Kanal A = SAĞ motor (ENA_RIGHT, IN1_RIGHT, IN2_RIGHT) | Kanal B = SOL motor (ENB_LEFT, IN3_LEFT, IN4_LEFT). Motorlar ters yönde dönüyorsa IN1/IN2 veya IN3/IN4 bağlantılarını yer değiştirin.
// es: Canal A = Motor DERECHO (ENA_RIGHT, IN1_RIGHT, IN2_RIGHT) | Canal B = Motor IZQUIERDO (ENB_LEFT, IN3_LEFT, IN4_LEFT). Si los motores giran en dirección incorrecta, intercambie las conexiones IN1/IN2 o IN3/IN4.
// pt-PT: Canal A = Motor DIREITO (ENA_RIGHT, IN1_RIGHT, IN2_RIGHT) | Canal B = Motor ESQUERDO (ENB_LEFT, IN3_LEFT, IN4_LEFT). Se os motores girarem na direção errada, troque as ligações IN1/IN2 ou IN3/IN4.
// pt-BR: Canal A = Motor DIREITO (ENA_RIGHT, IN1_RIGHT, IN2_RIGHT) | Canal B = Motor ESQUERDO (ENB_LEFT, IN3_LEFT, IN4_LEFT). Se os motores girarem na direção errada, troque as conexões IN1/IN2 ou IN3/IN4.

// en: Wemos D1 R2 GPIO pin numbers. D1=GPIO5, D2=GPIO4, D3=GPIO0, D4=GPIO2, D5=GPIO14, D6=GPIO12, D7=GPIO13, D8=GPIO15, D0=GPIO16
// tr: Wemos D1 R2 GPIO pin numaraları. D1=GPIO5, D2=GPIO4, D3=GPIO0, D4=GPIO2, D5=GPIO14, D6=GPIO12, D7=GPIO13, D8=GPIO15, D0=GPIO16
// es: Números de pin GPIO de Wemos D1 R2. D1=GPIO5, D2=GPIO4, D3=GPIO0, D4=GPIO2, D5=GPIO14, D6=GPIO12, D7=GPIO13, D8=GPIO15, D0=GPIO16
// pt-PT: Números de pino GPIO do Wemos D1 R2. D1=GPIO5, D2=GPIO4, D3=GPIO0, D4=GPIO2, D5=GPIO14, D6=GPIO12, D7=GPIO13, D8=GPIO15, D0=GPIO16
// pt-BR: Números de pino GPIO do Wemos D1 R2. D1=GPIO5, D2=GPIO4, D3=GPIO0, D4=GPIO2, D5=GPIO14, D6=GPIO12, D7=GPIO13, D8=GPIO15, D0=GPIO16
#define ENA_RIGHT   14  // D5 - PWM supported, safe at boot
#define IN1_RIGHT   12  // D6
#define IN2_RIGHT   13  // D7
#define ENB_LEFT     5  // D1 - PWM supported, safe at boot
#define IN3_LEFT     4  // D2
#define IN4_LEFT     0  // D3

// en: F1=D4(GPIO2) boot pin, stays HIGH at boot, initialized with INPUT_PULLUP then set as OUTPUT. F2=D0(GPIO16) digitalWrite only, does NOT support PWM. F3=D8(GPIO15) stays LOW at boot, safe for output after boot.
// tr: F1=D4(GPIO2) boot pini, boot'ta HIGH kalır, INPUT_PULLUP ile başlatılıp OUTPUT yapılır. F2=D0(GPIO16) sadece digitalWrite, PWM desteklemez. F3=D8(GPIO15) boot'ta LOW kalır, boot sonrası çıkış için güvenli.
// es: F1=D4(GPIO2) pin de boot, permanece HIGH en boot, inicializado con INPUT_PULLUP luego OUTPUT. F2=D0(GPIO16) solo digitalWrite, NO soporta PWM. F3=D8(GPIO15) permanece LOW en boot, seguro para salida tras boot.
// pt-PT: F1=D4(GPIO2) pino de boot, fica HIGH no boot, inicializado com INPUT_PULLUP depois OUTPUT. F2=D0(GPIO16) apenas digitalWrite, NÃO suporta PWM. F3=D8(GPIO15) fica LOW no boot, seguro para saída após boot.
// pt-BR: F1=D4(GPIO2) pino de boot, fica HIGH no boot, inicializado com INPUT_PULLUP depois OUTPUT. F2=D0(GPIO16) apenas digitalWrite, NÃO suporta PWM. F3=D8(GPIO15) fica LOW no boot, seguro para saída após boot.
#define F1_PIN       2  // D4
#define F2_PIN      16  // D0
#define F3_PIN      15  // D8

int currentSpeed = 153;

const int speedTable[11] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 229, 255};

bool f1State = false;
bool f2State = false;
bool f3State = false;

// en: ESP8266 uses analogWrite instead of LEDC. analogWriteFreq and analogWriteRange are set in setup().
// tr: ESP8266, LEDC yerine analogWrite kullanır. analogWriteFreq ve analogWriteRange setup() içinde ayarlanır.
// es: ESP8266 usa analogWrite en lugar de LEDC. analogWriteFreq y analogWriteRange se configuran en setup().
// pt-PT: ESP8266 usa analogWrite em vez de LEDC. analogWriteFreq e analogWriteRange são configurados no setup().
// pt-BR: ESP8266 usa analogWrite em vez de LEDC. analogWriteFreq e analogWriteRange são configurados no setup().
void setMotor(bool rightFwd, bool rightBack, int rightSpeed,
              bool leftFwd, bool leftBack, int leftSpeed) {
    digitalWrite(IN1_RIGHT, rightFwd);
    digitalWrite(IN2_RIGHT, rightBack);
    analogWrite(ENA_RIGHT, rightSpeed);
    digitalWrite(IN3_LEFT, leftFwd);
    digitalWrite(IN4_LEFT, leftBack);
    analogWrite(ENB_LEFT, leftSpeed);
}

void stopMotors() {
    setMotor(false, false, 0, false, false, 0);
    isStopped = true;
}

void moveForward()       { setMotor(true, false, currentSpeed, true, false, currentSpeed); }
void moveBackward()      { setMotor(false, true, currentSpeed, false, true, currentSpeed); }
void turnLeft()          { setMotor(false, true, currentSpeed, true, false, currentSpeed); }
void turnRight()         { setMotor(true, false, currentSpeed, false, true, currentSpeed); }
void moveForwardRight()  { setMotor(true, false, currentSpeed, true, false, currentSpeed / 2); }
void moveForwardLeft()   { setMotor(true, false, currentSpeed / 2, true, false, currentSpeed); }
void moveBackwardRight() { setMotor(false, true, currentSpeed, false, true, currentSpeed / 2); }
void moveBackwardLeft()  { setMotor(false, true, currentSpeed / 2, false, true, currentSpeed); }

void handleCommand(String cmd) {
    lastCommandTime = millis();
    isStopped = false;

    Serial.println("CMD: " + cmd);

    if (cmd == "F")           moveForward();
    else if (cmd == "B")      moveBackward();
    else if (cmd == "L")      turnLeft();
    else if (cmd == "R")      turnRight();
    else if (cmd == "S")      stopMotors();
    else if (cmd == "E")      moveForwardRight();
    else if (cmd == "Q")      moveForwardLeft();
    else if (cmd == "C")      moveBackwardRight();
    else if (cmd == "Z")      moveBackwardLeft();
    else if (cmd.startsWith("V") && cmd.length() == 2) {
        char level = cmd.charAt(1);
        if (level >= '0' && level <= '9')
            currentSpeed = speedTable[level - '0'];
        else if (level == 'A')
            currentSpeed = speedTable[10];
    }
    // en: F1, F2, F3 are general purpose digital outputs (HIGH=3.3V, LOW=0V). Assign functions as needed for your design. Note: F2(GPIO16) does not support PWM, use only for on/off control.
    // tr: F1, F2, F3 genel amaçlı dijital çıkışlardır (HIGH=3.3V, LOW=0V). Tasarımınıza uygun işlev atayabilirsiniz. Not: F2(GPIO16) PWM desteklemez, yalnızca aç/kapat kontrolü için kullanın.
    // es: F1, F2, F3 son salidas digitales de propósito general (HIGH=3.3V, LOW=0V). Asigne funciones según su diseño. Nota: F2(GPIO16) no soporta PWM, úselo solo para control on/off.
    // pt-PT: F1, F2, F3 são saídas digitais de uso geral (HIGH=3.3V, LOW=0V). Atribua funções conforme o seu design. Nota: F2(GPIO16) não suporta PWM, use apenas para controlo on/off.
    // pt-BR: F1, F2, F3 são saídas digitais de uso geral (HIGH=3.3V, LOW=0V). Atribua funções conforme o seu design. Nota: F2(GPIO16) não suporta PWM, use apenas para controle on/off.
    else if (cmd == "H") { f1State = true;  digitalWrite(F1_PIN, HIGH); }
    else if (cmd == "h") { f1State = false; digitalWrite(F1_PIN, LOW);  }
    else if (cmd == "K") { f2State = true;  digitalWrite(F2_PIN, HIGH); }
    else if (cmd == "k") { f2State = false; digitalWrite(F2_PIN, LOW);  }
    else if (cmd == "T") { f3State = true;  digitalWrite(F3_PIN, HIGH); }
    else if (cmd == "t") { f3State = false; digitalWrite(F3_PIN, LOW);  }
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {
        case WStype_DISCONNECTED:
            Serial.printf("[%u] Disconnected!\n", num);
            // en: Stop the car immediately when WebSocket connection is lost.
            // tr: WebSocket bağlantısı koptuğunda aracı hemen durdur.
            // es: Detener el coche inmediatamente cuando se pierde la conexión WebSocket.
            // pt-PT: Parar o carro imediatamente quando a ligação WebSocket é perdida.
            // pt-BR: Parar o carro imediatamente quando a conexão WebSocket é perdida.
            stopMotors();
            break;

        case WStype_CONNECTED: {
            IPAddress ip = webSocket.remoteIP(num);
            Serial.printf("[%u] Connected from %s\n", num, ip.toString().c_str());
            webSocket.sendTXT(num, "ESP8266 Wemos D1 R2 Connected!");
            break;
        }

        case WStype_TEXT: {
            String cmd = String((char*)payload);
            cmd.trim();
            if (cmd == "ping") {
                webSocket.sendTXT(num, "pong");
                lastCommandTime = millis();
                return;
            }
            handleCommand(cmd);
            break;
        }

        default:
            break;
    }
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    pinMode(IN1_RIGHT, OUTPUT);
    pinMode(IN2_RIGHT, OUTPUT);
    pinMode(IN3_LEFT, OUTPUT);
    pinMode(IN4_LEFT, OUTPUT);
    pinMode(ENA_RIGHT, OUTPUT);
    pinMode(ENB_LEFT, OUTPUT);

    // en: F1(GPIO2) and F3(GPIO15) are boot-sensitive pins. Initialized with INPUT_PULLUP first, then set as OUTPUT to avoid boot issues.
    // tr: F1(GPIO2) ve F3(GPIO15) boot'a duyarlı pinlerdir. Boot sorunlarını önlemek için önce INPUT_PULLUP ile başlatılır, sonra OUTPUT yapılır.
    // es: F1(GPIO2) y F3(GPIO15) son pines sensibles al boot. Se inicializan primero con INPUT_PULLUP, luego como OUTPUT para evitar problemas de boot.
    // pt-PT: F1(GPIO2) e F3(GPIO15) são pinos sensíveis ao boot. Inicializados primeiro com INPUT_PULLUP, depois como OUTPUT para evitar problemas de boot.
    // pt-BR: F1(GPIO2) e F3(GPIO15) são pinos sensíveis ao boot. Inicializados primeiro com INPUT_PULLUP, depois como OUTPUT para evitar problemas de boot.
    pinMode(F1_PIN, INPUT_PULLUP);
    delay(10);
    pinMode(F1_PIN, OUTPUT);
    digitalWrite(F1_PIN, LOW);

    pinMode(F2_PIN, OUTPUT);
    digitalWrite(F2_PIN, LOW);

    pinMode(F3_PIN, INPUT_PULLUP);
    delay(10);
    pinMode(F3_PIN, OUTPUT);
    digitalWrite(F3_PIN, LOW);

    // en: Configure PWM frequency and range for ESP8266.
    // tr: ESP8266 için PWM frekansı ve aralığını yapılandır.
    // es: Configurar frecuencia y rango PWM para ESP8266.
    // pt-PT: Configurar frequência e intervalo PWM para ESP8266.
    // pt-BR: Configurar frequência e intervalo PWM para ESP8266.
    analogWriteFreq(1000);
    analogWriteRange(255);

    // en: lastCommandTime is initialized before stopMotors() to prevent the timeout from triggering immediately at startup.
    // tr: lastCommandTime, stopMotors()'dan önce başlatılır, böylece başlangıçta zaman aşımı tetiklenmez.
    // es: lastCommandTime se inicializa antes de stopMotors() para evitar que el timeout se active inmediatamente al inicio.
    // pt-PT: lastCommandTime é inicializado antes de stopMotors() para evitar que o timeout seja ativado imediatamente no arranque.
    // pt-BR: lastCommandTime é inicializado antes de stopMotors() para evitar que o timeout seja ativado imediatamente na inicialização.
    lastCommandTime = millis();
    stopMotors();

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("Connected! IP: ");
    Serial.println(WiFi.localIP());

    webSocket.begin();
    webSocket.onEvent(webSocketEvent);
    Serial.println("WebSocket server started on port 81");
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        // en: Stop the car and attempt to reconnect when WiFi is lost.
        // tr: WiFi bağlantısı koptuğunda aracı durdur ve yeniden bağlanmayı dene.
        // es: Detener el coche e intentar reconectar cuando se pierde el WiFi.
        // pt-PT: Parar o carro e tentar reconectar quando o WiFi é perdido.
        // pt-BR: Parar o carro e tentar reconectar quando o WiFi é perdido.
        stopMotors();
        Serial.println("WiFi lost, reconnecting...");
        WiFi.reconnect();
        delay(1000);
        return;
    }

    webSocket.loop();

    // en: If no command is received for 500ms, stop the car automatically.
    // tr: 500ms boyunca komut gelmezse aracı otomatik olarak durdur.
    // es: Si no se recibe ningún comando en 500ms, detener el coche automáticamente.
    // pt-PT: Se não for recebido nenhum comando em 500ms, parar o carro automaticamente.
    // pt-BR: Se nenhum comando for recebido em 500ms, parar o carro automaticamente.
    if (millis() - lastCommandTime > TIMEOUT && !isStopped) {
        stopMotors();
    }
}