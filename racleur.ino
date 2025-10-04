/*racleur v1.0 by HubertAgri*/

  #include <ESP8266WiFi.h>
 
  const char* ssid = "TP-Link_A574";
  const char* password = "22189271";
  
  //Définition du port du serveur web sur 80 (http)
  WiFiServer server(8080);
 
  //Délai après activation d'un relais
  int delai = 1000;

  //Pinout
  int r1 = 5;  //Relais 1 = avancer gd couloir - D1
  int r2 = 16;   //Relais 2 = stopper gd couloir - D0
  int r3 = 4;   //Relais 3 = reculer gd couloir - D2
  int r4 = 14;  //Relais 4 = avancer pt couloir - D5
  int r5 = 12;  //Relais 5 = stopper pt couloir - D6
  int r6 = 13;  //Relais 6 = reculer pt couloir - D7

void setup() {
  //Init communication série
  Serial.begin(115200);
  
  delay(1000);

  //Pinout
  pinMode(r1, OUTPUT);
  pinMode(r2, OUTPUT);
  pinMode(r3, OUTPUT);
  pinMode(r4, OUTPUT);
  pinMode(r5, OUTPUT);
  pinMode(r6, OUTPUT);

  //Contrôle led esp
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000);

  //Connexion wifi
  Serial.println();
  Serial.print("Connexion à ");
  Serial.print(ssid);
  Serial.print (" en cours");
  delay(1000);
 
  WiFi.begin(ssid, password);

  //Connexion wifi
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    //digitalWrite(LED_BUILTIN, LOW);
    Serial.print(".");
    delay(1000);
    //digitalWrite(LED_BUILTIN, HIGH);
  }

  //Wifi connecté
  Serial.println("Connexion réussie !");
  delay(100);
  //digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  //Démmarrage du serveur
  server.begin();
  Serial.println("Serveur demarré!");
 
  //Affichage de l'adresse IP
  Serial.print("IP = ");
  Serial.print(WiFi.localIP());
}

void a1() {
 digitalWrite(r1, HIGH);
 delay(delai);
 digitalWrite(r1, LOW);
 delay(delai);
}

void s1() {
  digitalWrite(r2, HIGH);
  delay(delai);
  digitalWrite(r2, LOW);
  delay(delai);
}

void re1() {
  digitalWrite(r3, HIGH);
  delay(delai);
  digitalWrite(r3, LOW);
  delay(delai);
}

void a2() {
  digitalWrite(r4, HIGH);
  delay(delai);
  digitalWrite(r4, LOW);
  delay(delai);
}

void s2() {
  digitalWrite(r5, HIGH);
  delay(delai);
  digitalWrite(r5, LOW);
  delay(delai);
}

void re2() {
  digitalWrite(r6, HIGH);
  delay(delai);
  digitalWrite(r6, LOW);
  delay(delai);
}
/*void blinkFast() {
  digitalWrite(LED_BUILTIN, LOW);
  delay (100);
  digitalWrite(LED_BUILTIN, HIGH);
  delay(100);
}*/


void loop() {
  WiFiClient client;

  // Vérification si le client est connecté
  client = server.available();
  if (!client)
  {
    return;
  }
 
  // Attendre si le client envoie des données ...
  Serial.println("Client connecté");
  while(!client.available()){
    delay(1);
    //blinkFast();
  }
 
  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();

  if (request.indexOf("/a1") != -1)  {
    a1();
  }
  if (request.indexOf("/s1") != -1)  {
    s1();
  }
  if (request.indexOf("/re1") != -1)  {
    re1();
  }
  if (request.indexOf("/a2") != -1)  {
    a2();
  }
  if (request.indexOf("/s2") != -1)  {
    s2();
  }
  if (request.indexOf("/re2") != -1)  {
    re2();
  }
 
  // Réponse
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println(""); 
  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println("<br>");
  client.println("<a1>Racleurs GAEC LE JOLIVET</a1>");
  client.println("<br>");
  client.println("<a2>Grand Couloir</a2>");
  client.println("<br>");
  client.println("<a href=\"/a1\"\"><button>av gd couloir</button></a>");
  client.println("<br>");
  client.println("<a href=\"/s1\"\"><button>stop gd couloir</button></a><br />");
  //client.println("<br>");
  client.println("<a href=\"/re1\"\"><button>ar gd couloir</button></a><br />");
  client.println("<br>");
  client.println("<a2>Petit Couloir</a2>"); 
  client.println("<br>");
  client.println("<a href=\"/a2\"\"><button>av pt couloir</button></a><br />"); 
  //client.println("<br>");
  client.println("<a href=\"/s2\"\"><button>stop pt couloir</button></a><br />"); 
  //client.println("<br>");
  client.println("<a href=\"/re2\"\"><button>ar pt couloir</button></a><br />"); 
  //client.println("<br>");
  client.println("</html>");
 
  delay(1);
  Serial.println("Client deconnecté");
  Serial.println("");
 
  }
