// Trabalho Modo AP, Discentes: Luis Felipe Lopes, Ruan Lopes.

#include <WiFi.h> //Inclui a biblioteca do WiFi

const char* ssid = "ESP32-Luis"; //Define o nome do ponto de acesso
const char* pass = "12345678"; //Define a senha de acesso
 
WiFiServer sv(80); //Cria um servidor na porta 80

void setup() {
  Serial.begin(115200); //Inicia o monitor serial
  // O pino 48 do ESP32-S3 está ligado a um LED RGB embutido (WS2812)
  neopixelWrite(48, 0, 0, 0); // Garante que inicie desligado
  delay(10);  //Atraso de 10 milissegundos

  Serial.println("\n");
  WiFi.softAP(ssid, pass); //Inicia o ponto de acesso
  Serial.print("Se conectando a: "); //Imprime mensagem sobre o nome do ponto de acesso
  Serial.println(ssid);

  IPAddress ip = WiFi.softAPIP(); //Endereço de IP
  
  Serial.print("Endereço de IP: "); //Imprime o endereço de IP
  Serial.println(ip);

  sv.begin(); //Inicia o servidor 
  Serial.println("Servidor online"); //Imprime a mensagem de início
}

void loop() {
  WiFiClient client = sv.available(); //Cria o objeto cliente

  if (client) {
    String line = "";

    while (client.connected()) { //Enquanto estiver conectado
      if (client.available()) { //Se estiver disponível
        char c = client.read(); //Lê os caracteres recebidos
        if (c == '\n') { //Se houver uma quebra de linha
          if (line.length() == 0) { //Se a nova linha tiver 0 de tamanho
            client.println("HTTP/1.1 200 OK"); //Envio padrão de início de comunicação
            client.println("Content-type:text/html; charset=UTF-8");
            client.println();

            // Renderiza um HTML completo, responsivo e com CSS moderno
            client.print(R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Controle RGB</title>
    <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #1e1e24; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; color: #fff;}
        .container { background-color: #2b2b36; padding: 40px; border-radius: 12px; box-shadow: 0 10px 30px rgba(0,0,0,0.5); text-align: center; max-width: 400px; width: 90%; }
        h1 { color: #00e5ff; font-size: 26px; margin-bottom: 8px; }
        p { color: #a0a0b0; font-size: 15px; margin-bottom: 30px; line-height: 1.5; }
        .btn { display: inline-block; padding: 15px 30px; margin: 10px; font-size: 16px; font-weight: bold; color: white; text-decoration: none; border-radius: 8px; transition: all 0.3s ease; }
        .btn-on { background-color: #00c853; box-shadow: 0 4px 15px rgba(0, 200, 83, 0.4); }
        .btn-on:hover { background-color: #00e676; transform: translateY(-2px); box-shadow: 0 6px 20px rgba(0, 200, 83, 0.6); }
        .btn-off { background-color: #ff1744; box-shadow: 0 4px 15px rgba(255, 23, 68, 0.4); }
        .btn-off:hover { background-color: #ff5252; transform: translateY(-2px); box-shadow: 0 6px 20px rgba(255, 23, 68, 0.6); }
        .footer { margin-top: 30px; font-size: 12px; color: #666; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Painel do ESP32-S3</h1>
        <p>Controle do LED RGB inteligente. Cancele ou altere o status do hardware em tempo real pela rede Wi-Fi.</p>
        <a href="/ligar" class="btn btn-on">LIGAR LED</a>
        <a href="/desligar" class="btn btn-off">DESLIGAR</a>
        <div class="footer">Servidor Web Wi-Fi | Integrado ao ESP32</div>
    </div>
</body>
</html>
)rawliteral");

            client.println();
            break;
          } else {   
            line = "";
          }
        } else if (c != '\r') { 
          line += c;
        }

        if (line.endsWith("GET /ligar")) { //Se a linha terminar com "/ligar", liga o led
          neopixelWrite(48, 255, 255, 255); // Define a cor do LED e liga           
        }
        if (line.endsWith("GET /desligar")) { //Se a linha terminar com "/desligar", desliga o led
          neopixelWrite(48, 0, 0, 0); // Desliga o led
        }
      }
    }

    client.stop(); //Para o cliente
  }
}