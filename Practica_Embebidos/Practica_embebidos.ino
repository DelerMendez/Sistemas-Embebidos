#include "StateMachineLib.h"
#include "AsyncTaskLib.h"
#include "DHT.h"

// -------- PINES --------
#define DHTPIN 12
#define DHTTYPE DHT11
#define LDR_PIN 34
#define BTN 4
#define BTN_GAS 27        // PIN sensor de gas (botón)

#define LED_R 5
#define LED_G 19
#define LED_B 21

// -------- OBJETOS --------
DHT dht(DHTPIN, DHTTYPE);
StateMachine machine(6, 15);

// -------- ESTADOS --------
enum States {
  INICIO,
  MON_TEMP,
  MON_HUM,
  MON_LUZ,
  ALERTA,
  ALARMA
};

// -------- VARIABLES --------
float temperatura = 0;
float humedad = 0;
int luz = 0;

bool boton = false;
bool gas = false;
int intentos = 0;

unsigned long tiempoCambio = 0;

// -------- TAREAS --------
AsyncTask taskTemp(1500, true, [](){
  temperatura = dht.readTemperature();
});

AsyncTask taskHum(1800, true, [](){
  humedad = dht.readHumidity();
});

AsyncTask taskLuz(1000, true, [](){
  int adc = analogRead(LDR_PIN);
  luz = map(adc, 0, 4095, 0, 100);
});

// TaskDisplay: imprime por Serial cada 2 segundos
AsyncTask taskDisplay(2000, true, [](){
  Serial.println("==============================");
  Serial.print("Temperatura : "); Serial.print(temperatura); Serial.println(" C");
  Serial.print("Humedad     : "); Serial.print(humedad);     Serial.println(" %");
  Serial.print("Luz         : "); Serial.print(luz);         Serial.println(" %");
  Serial.print("Gas activo  : "); Serial.println(gas ? "SI" : "NO");

  // Estado actual
  Serial.print("Estado      : ");
  switch(machine.GetState()){
    case INICIO:    Serial.println("INICIO");    break;
    case MON_TEMP:  Serial.println("MON_TEMP");  break;
    case MON_HUM:   Serial.println("MON_HUM");   break;
    case MON_LUZ:   Serial.println("MON_LUZ");   break;
    case ALERTA:    Serial.println("ALERTA");    break;
    case ALARMA:    Serial.println("ALARMA");    break;
    default:        Serial.println("DESCONOCIDO"); break;
  }
  Serial.println("==============================");
});

// -------- FUNCIONES LED --------
void apagarLeds(){
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_B, LOW);
}

void blink(int pin, int onT, int offT){
  static unsigned long t = 0;
  static bool estado = false;
  static int intervalo = onT;

  if (millis() - t >= intervalo){
    t = millis();
    estado = !estado;
    digitalWrite(pin, estado);
    intervalo = estado ? onT : offT;
  }
}

// -------- ACCIONES DE ESTADO --------

void estadoInicio(){
  blink(LED_G, 200, 200);
}

void estadoMonTemp(){
  digitalWrite(LED_G, HIGH);
}

void estadoMonHum(){
  digitalWrite(LED_G, HIGH);
}

void estadoMonLuz(){
  digitalWrite(LED_G, HIGH);
}

void estadoAlerta(){
  blink(LED_B, 500, 900);
}

void estadoAlarma(){
  blink(LED_R, 100, 300);
}

// -------- CONFIGURACION --------

void configurar(){

  // Inicio → MON_TEMP
  machine.AddTransition(INICIO, MON_TEMP, [](){
    return boton;
  });

  // Ciclo monitoreo por tiempo
  machine.AddTransition(MON_TEMP, MON_HUM, [](){
    return millis() - tiempoCambio > 4000;
  });
  machine.AddTransition(MON_HUM, MON_TEMP, [](){
    return millis() - tiempoCambio > 3000;
  });

  // MON_TEMP → MON_LUZ: 2 segundos + sensor de gas activo
  machine.AddTransition(MON_TEMP, MON_LUZ, [](){
    return (millis() - tiempoCambio > 2000) && gas;
  });

  machine.AddTransition(MON_LUZ, MON_TEMP, [](){
    return millis() - tiempoCambio > 5000;
  });

  // Condiciones de alerta
  machine.AddTransition(MON_TEMP, ALERTA, [](){
    return temperatura > 25;
  });
  machine.AddTransition(MON_HUM, ALERTA, [](){
    return humedad < 60;
  });
  machine.AddTransition(MON_LUZ, ALERTA, [](){
    return luz < 60;
  });

  // ALERTA → MON_TEMP después de 3 segundos
  machine.AddTransition(ALERTA, MON_TEMP, [](){
    return millis() - tiempoCambio > 3000;
  });

  // ALERTA → ALARMA: 3 intentos con temp > 30
  machine.AddTransition(ALERTA, ALARMA, [](){
    if (temperatura > 30){
      intentos++;
    }
    return intentos >= 3;
  });

  // ALARMA → INICIO
  machine.AddTransition(ALARMA, INICIO, [](){
    if (boton) {
      intentos = 0;
      return true;
    }
    return false;
  });

  // Reset tiempo al entrar
  machine.SetOnEntering(MON_TEMP, [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(MON_HUM,  [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(MON_LUZ,  [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(ALERTA,   [](){ tiempoCambio = millis(); intentos = 0; apagarLeds(); });
  machine.SetOnEntering(INICIO,   [](){ apagarLeds(); });
  machine.SetOnEntering(ALARMA,   [](){ apagarLeds(); });

}

// -------- SETUP --------

void setup() {

  Serial.begin(115200);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  pinMode(BTN_GAS, INPUT_PULLUP);

  dht.begin();

  taskTemp.Start();
  taskHum.Start();
  taskLuz.Start();
  taskDisplay.Start();      // Inicia tarea de display

  configurar();
  machine.SetState(INICIO, true, true);
}

// -------- LOOP --------

void loop() {

  boton = digitalRead(BTN) == LOW;
  gas   = digitalRead(BTN_GAS) == LOW;

  taskTemp.Update();
  taskHum.Update();
  taskLuz.Update();
  taskDisplay.Update();     // Actualiza tarea de display

  machine.Update();

  // Acciones continuas por estado
  switch(machine.GetState()){
    case INICIO:   estadoInicio();   break;
    case MON_TEMP: estadoMonTemp();  break;
    case MON_HUM:  estadoMonHum();   break;
    case MON_LUZ:  estadoMonLuz();   break;
    case ALERTA:   estadoAlerta();   break;
    case ALARMA:   estadoAlarma();   break;
  }
}