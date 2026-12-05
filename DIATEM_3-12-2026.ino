// DIATEM - SmartCheck Pro (Version Unificada)
// Integra: Medicion fisica INA226 + TFT ST7735 + Portal Cautivo + Telemetria App Android
// Incluye exportacion a PDF por modulo y PDF completo

#include <Wire.h>
#include <SPI.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <math.h>

#include <INA226_WE.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ======================================================
// PINES
// ======================================================
#define INA_SDA 8
#define INA_SCL 9

#define TFT_CS   10
#define TFT_MOSI 11
#define TFT_SCLK 12
#define TFT_DC   13
#define TFT_RST  14

#define BTN_1 4
#define BTN_2 5

// ======================================================
// INA226
// ======================================================
#define INA226_ADDRESS 0x40
INA226_WE ina226(&Wire, INA226_ADDRESS);

bool inaDisponible = false;
const float SHUNT_OHMS = 0.003;
const float INA_MAX_CURRENT_A = 20.0;

// ======================================================
// TFT
// ======================================================
Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);
GFXcanvas16 frameTFT(128, 128);
const uint16_t COLOR_GRID = 0x4208;

// Logo UTN 64 x 76 pixels
const uint8_t logoUTN[] PROGMEM = {
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0x7F,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0x7F,0xFC,0x00,0x3F,0xFC,0x00,0x3F,0xFE,
0x7F,0xFC,0x00,0x3F,0xFC,0x00,0x3F,0xFE,
0x7F,0xFE,0x00,0x3F,0xFC,0x00,0x7F,0xFE,
0x3F,0xFE,0x00,0x3F,0xFC,0x00,0x7F,0xFE,
0x3F,0xFF,0x00,0x3F,0xFC,0x00,0xFF,0xFC,
0x3F,0xFF,0x80,0x3F,0xFC,0x00,0xFF,0xFC,
0x1F,0xFF,0x80,0x3F,0xFC,0x01,0xFF,0xF8,
0x1F,0xFF,0xC0,0x3F,0xFC,0x03,0xFF,0xF8,
0x0F,0xFF,0xE0,0x3F,0xFC,0x07,0xFF,0xF8,
0x0F,0xFF,0xF0,0x3F,0xFC,0x0F,0xFF,0xF0,
0x07,0xFF,0xFC,0x3F,0xFC,0x3F,0xFF,0xE0,
0x07,0xFF,0xFF,0x3F,0xFC,0xFF,0xFF,0xE0,
0x03,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xC0,
0x01,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x80,
0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x80,
0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,
0x00,0x7F,0xFF,0xFF,0xFF,0xFF,0xFE,0x00,
0x00,0x3F,0xFF,0xFF,0xFF,0xFF,0xFC,0x00,
0x00,0x1F,0xFF,0xFF,0xFF,0xFF,0xF8,0x00,
0x00,0x07,0xFF,0xFF,0xFF,0xFF,0xE0,0x00,
0x00,0x03,0xFF,0xFF,0xFF,0xFF,0xC0,0x00,
0x00,0x00,0xFF,0xFF,0xFF,0xFF,0x00,0x00,
0x00,0x00,0x7F,0xFF,0xFF,0xFE,0x00,0x00,
0x00,0x00,0x0F,0xFF,0xFF,0xF8,0x00,0x00,
0x00,0x00,0x01,0xFF,0xFF,0xC0,0x00,0x00,
0x00,0x00,0x00,0xFF,0xFF,0x00,0x00,0x00,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
0x00,0x00,0x00,0xFF,0xFF,0x00,0x00,0x00,
0x00,0x00,0x03,0xFF,0xFF,0xC0,0x00,0x00,
0x00,0x00,0x1F,0xFF,0xFF,0xF8,0x00,0x00,
0x00,0x00,0x7F,0xFF,0xFF,0xFE,0x00,0x00,
0x00,0x01,0xFF,0xFF,0xFF,0xFF,0x80,0x00,
0x00,0x03,0xFF,0xFF,0xFF,0xFF,0xC0,0x00,
0x00,0x07,0xFF,0xFF,0xFF,0xFF,0xF0,0x00,
0x00,0x1F,0xFF,0xFF,0xFF,0xFF,0xF8,0x00,
0x00,0x3F,0xFF,0xFF,0xFF,0xFF,0xFC,0x00,
0x00,0x7F,0xFF,0xFF,0xFF,0xFF,0xFE,0x00,
0x00,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,
0x01,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x80,
0x01,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x80,
0x03,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xC0,
0x07,0xFF,0xFF,0x3F,0xFC,0x7F,0xFF,0xE0,
0x07,0xFF,0xFC,0x3F,0xFC,0x3F,0xFF,0xF0,
0x0F,0xFF,0xF0,0x3F,0xFC,0x0F,0xFF,0xF0,
0x0F,0xFF,0xE0,0x3F,0xFC,0x07,0xFF,0xF8,
0x1F,0xFF,0xC0,0x3F,0xFC,0x03,0xFF,0xF8,
0x1F,0xFF,0x80,0x3F,0xFC,0x01,0xFF,0xFC,
0x3F,0xFF,0x00,0x3F,0xFC,0x00,0xFF,0xFC,
0x3F,0xFF,0x00,0x3F,0xFC,0x00,0xFF,0xFC,
0x3F,0xFE,0x00,0x3F,0xFC,0x00,0x7F,0xFE,
0x7F,0xFE,0x00,0x3F,0xFC,0x00,0x3F,0xFE,
0x7F,0xFC,0x00,0x3F,0xFC,0x00,0x3F,0xFE,
0x7F,0xFC,0x00,0x3F,0xFC,0x00,0x3F,0xFE,
0x7F,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF,
0xFF,0xF8,0x00,0x3F,0xFC,0x00,0x1F,0xFF
};

// ======================================================
// WIFI, SERVIDOR Y TELEMETRIA APP
// ======================================================
const char* ssid = "DIATEM";
DNSServer dnsServer;
WebServer server(80);
IPAddress apIP(192, 168, 4, 1);

File archivoSubida;
String ultimoDiagnosticoJSON = "";

// ======================================================
// ESTADOS Y POTENCIAS (MEDICION FISICA)
// ======================================================
enum EstadoPantalla { PANTALLA_SELECCION, PANTALLA_MEDICION, PANTALLA_DIAGNOSTICO };
EstadoPantalla pantallaActual = PANTALLA_SELECCION;

const int POTENCIAS[] = { 5, 10, 12, 15, 18, 20, 25, 30, 33, 45, 65, 67, 120, -1 };
const char* ETIQUETAS_POTENCIA[] = {
  "5W","10W","12W","15W","18W","20W","25W","30W","33W","45W","65W","67W","120W","No se"
};
const int CANT_POTENCIAS = sizeof(POTENCIAS) / sizeof(POTENCIAS[0]);

int opcionPotencia = 0;
int potenciaSeleccionadaW = -1;
bool potenciaConfirmada = false;
unsigned long idPrueba = 0;

const float FRACCION_POTENCIA_OK = 0.90;
bool potenciaInsuficiente = false;

// Intervalos
const unsigned long INTERVALO_MEDICION = 500;
const unsigned long INTERVALO_RIPPLE = 2;
const unsigned long INTERVALO_DIAG = 10;
const unsigned long INTERVALO_HIST = 1000;

// Umbrales
const float V_MIN_OK = 4.75;
const float V_NO_CARGA = 0.50;
const float I_NO_CARGA_A = 0.05;
const unsigned long TIEMPO_NO_CARGA = 3000;
const unsigned long TIEMPO_V_BAJO = 2000;
const float RIPPLE_MAX_VPP = 0.30;
const float BOOT_CAIDA_V = 3.0;
const float BOOT_V_FINAL = 2.0;
const float BOOT_I_PREV_A = 0.50;
const int BOOT_EVENTOS_FALLA = 3;
const float PD_SALTO_V = 2.5;
const float THROTTLE_CAIDA_A = 0.80;
const float THROTTLE_I_MIN_A = 0.50;
const float THROTTLE_ESTABILIDAD_A = 0.20;
const float PENDIENTE_FIN_MIN = -0.020;
const float PENDIENTE_FIN_MAX = -0.001;

// Mediciones
float corriente_mA = 0.0, tension_V = 0.0, shunt_mV = 0.0, potencia_mW = 0.0;
float V_rapido = 0.0, I_rapida_A = 0.0, V_prev = 5.0, I_prev_A = 0.0;
bool lecturaPreviaValida = false;

unsigned long ultimaMedicion = 0, ultimoRipple = 0, ultimoDiag = 0, ultimoHistorico = 0;

bool estadisticasInicializadas = false;
float corrienteMin = 0.0, corrienteMax = 0.0;
float tensionMin = 0.0, tensionMax = 0.0;
float potenciaMin = 0.0, potenciaMax = 0.0;

#define NUM_MUESTRAS 128
float historialCorriente[NUM_MUESTRAS];
int cantidadMuestras = 0;

#define HIST_SIZE 61
float hist_I[HIST_SIZE];
int hist_idx = 0, hist_count = 0;

float V_max_ventana = -100.0, V_min_ventana = 100.0, rippleVpp = 0.0;
unsigned long inicioVentanaRipple = 0;
int rippleMalas = 0, rippleBuenas = 0;
bool fallaRipple = false;

int contadorBootloop = 0;
bool bootBloqueado = false, fallaBootloop = false;

bool cargaRapidaDetectada = false;
int voltajeCargaRapida = 0;

bool throttlingDetectado = false;
bool finCargaDetectado = false;
float pendienteCarga = 0.0;

bool noCargando = false, voltajeBajo = false;
unsigned long inicioNoCarga = 0, inicioVoltajeBajo = 0;

bool btn1Anterior = HIGH, btn1Estable = HIGH;
unsigned long debounceBtn1 = 0;
bool btn2Anterior = HIGH, btn2Estable = HIGH;
unsigned long debounceBtn2 = 0;
const unsigned long DEBOUNCE_MS = 50;

int ultimaFirmaDiagnostico = -999;

// ======================================================
// FUNCIONES GENERALES TFT Y DIAGNOSTICO ELECTRICO
// ======================================================
void enviarFrame() {
  tft.drawRGBBitmap(0, 0, frameTFT.getBuffer(), 128, 128);
}

int fallaActual() {
  if (!inaDisponible) return 7;
  if (noCargando) return 1;
  if (fallaBootloop) return 2;
  if (voltajeBajo) return 3;
  if (fallaRipple) return 4;
  if (throttlingDetectado) return 5;
  if (potenciaInsuficiente) return 6;
  return 0;
}

bool hayFalla() { return fallaActual() != 0; }

int firmaDiagnostico() {
  int falla = fallaActual();
  if (falla != 0) return falla;
  if (finCargaDetectado) return 100;
  if (cargaRapidaDetectada) return 200 + voltajeCargaRapida;
  return 0;
}

void evaluarPotenciaSeleccionada() {
  potenciaInsuficiente = false;
  if (!potenciaConfirmada || potenciaSeleccionadaW < 0 || tension_V < V_NO_CARGA) return;
  float potenciaW = potencia_mW / 1000.0;
  if (potenciaW < (potenciaSeleccionadaW * FRACCION_POTENCIA_OK)) potenciaInsuficiente = true;
}

void mostrarUTN() {
  frameTFT.fillScreen(ST77XX_WHITE);
  frameTFT.drawBitmap(32, 4, logoUTN, 64, 76, ST77XX_BLACK);
  frameTFT.setTextWrap(false);
  frameTFT.setTextSize(2);
  frameTFT.setTextColor(ST77XX_BLACK);
  frameTFT.setCursor(10, 94);
  frameTFT.print("UTN - FRT");
  enviarFrame();
  delay(3000);
}

void mostrarDIATEM() {
  frameTFT.fillScreen(ST77XX_BLACK);
  frameTFT.setTextWrap(false);
  frameTFT.setTextSize(2);
  frameTFT.setTextColor(ST77XX_CYAN);
  frameTFT.setCursor(34, 2);
  frameTFT.print("DIATEM");
  frameTFT.drawFastHLine(0, 19, 128, ST77XX_WHITE);
  frameTFT.setTextSize(1);
  frameTFT.setTextColor(ST77XX_WHITE);
  frameTFT.setCursor(3, 27); frameTFT.print("Diagnostico Integral");
  frameTFT.setCursor(3, 37); frameTFT.print("y Analisis Electronico");
  frameTFT.setCursor(3, 47); frameTFT.print("de Terminales Moviles");
  frameTFT.setTextColor(ST77XX_YELLOW);
  frameTFT.setCursor(3, 74); frameTFT.print("Gomez Juarez");
  frameTFT.setCursor(3, 84); frameTFT.print("Gabriela Carolina");
  frameTFT.setCursor(3, 101); frameTFT.print("Navarro Franco");
  frameTFT.setCursor(3, 111); frameTFT.print("Emmanuel");
  enviarFrame();
  delay(5000);
}

void dibujarOpcionPotencia(int indice, int x, int y, int w, int h) {
  bool seleccionada = (indice == opcionPotencia);
  if (seleccionada) {
    frameTFT.fillRect(x, y, w, h, ST77XX_CYAN);
    frameTFT.setTextColor(ST77XX_BLACK);
  } else {
    frameTFT.drawRect(x, y, w, h, ST77XX_WHITE);
    frameTFT.setTextColor(ST77XX_WHITE);
  }
  frameTFT.setTextSize(1);
  const char* texto = ETIQUETAS_POTENCIA[indice];
  int cursorX = x + (w - (int)strlen(texto) * 6) / 2;
  int cursorY = y + (h - 8) / 2;
  frameTFT.setCursor(cursorX, cursorY);
  frameTFT.print(texto);
}

void dibujarMenuPotencia() {
  frameTFT.fillScreen(ST77XX_BLACK);
  frameTFT.setTextWrap(false);
  frameTFT.setTextSize(1);
  frameTFT.setTextColor(ST77XX_CYAN);
  frameTFT.setCursor(25, 2);  frameTFT.print("Seleccione la");
  frameTFT.setCursor(17, 12); frameTFT.print("potencia de su");
  frameTFT.setCursor(38, 22); frameTFT.print("cargador");
  frameTFT.drawFastHLine(0, 33, 128, COLOR_GRID);
  dibujarOpcionPotencia(0, 1, 38, 30, 17);  dibujarOpcionPotencia(1, 33, 38, 30, 17);
  dibujarOpcionPotencia(2, 65, 38, 30, 17); dibujarOpcionPotencia(3, 97, 38, 30, 17);
  dibujarOpcionPotencia(4, 1, 58, 30, 17);  dibujarOpcionPotencia(5, 33, 58, 30, 17);
  dibujarOpcionPotencia(6, 65, 58, 30, 17); dibujarOpcionPotencia(7, 97, 58, 30, 17);
  dibujarOpcionPotencia(8, 1, 78, 30, 17);  dibujarOpcionPotencia(9, 33, 78, 30, 17);
  dibujarOpcionPotencia(10, 65, 78, 30, 17); dibujarOpcionPotencia(11, 97, 78, 30, 17);
  dibujarOpcionPotencia(12, 14, 101, 46, 19); dibujarOpcionPotencia(13, 68, 101, 46, 19);
  enviarFrame();
}

void imprimirEscalaCanvas(float valor, int y) {
  frameTFT.setCursor(1, y);
  if (fabsf(valor) >= 100.0) frameTFT.print(valor, 0);
  else frameTFT.print(valor, 1);
}

void dibujarMedicion() {
  frameTFT.fillScreen(ST77XX_BLACK);
  frameTFT.setTextWrap(false);
  frameTFT.setTextSize(1);

  frameTFT.setTextColor(ST77XX_GREEN);  frameTFT.setCursor(5, 6);  frameTFT.print("Corr.");
  frameTFT.setTextColor(ST77XX_YELLOW); frameTFT.setCursor(47, 6); frameTFT.print("Tens.");
  frameTFT.setTextColor(ST77XX_CYAN);   frameTFT.setCursor(91, 6); frameTFT.print("Pot.");

  frameTFT.drawFastHLine(0, 20, 128, COLOR_GRID);
  frameTFT.drawFastVLine(42, 0, 42, COLOR_GRID);
  frameTFT.drawFastVLine(84, 0, 42, COLOR_GRID);
  frameTFT.drawFastHLine(0, 41, 128, ST77XX_WHITE);

  frameTFT.setTextColor(ST77XX_GREEN);  frameTFT.setCursor(2, 27);  frameTFT.print(corriente_mA, 1); frameTFT.print("mA");
  frameTFT.setTextColor(ST77XX_YELLOW); frameTFT.setCursor(45, 27); frameTFT.print(tension_V, 2);    frameTFT.print("V");
  frameTFT.setTextColor(ST77XX_CYAN);   frameTFT.setCursor(86, 27);
  if (potencia_mW >= 1000.0) { frameTFT.print(potencia_mW / 1000.0, 1); frameTFT.print("W"); }
  else { frameTFT.print(potencia_mW, 0); frameTFT.print("mW"); }

  const int ejeX = 31, grafX = 32, grafY = 43, grafW = 95, grafH = 72;
  if (cantidadMuestras < 2) {
    frameTFT.setTextColor(ST77XX_WHITE);
    frameTFT.setCursor(37, 75);
    frameTFT.print("Esperando...");
  } else {
    float minimo = historialCorriente[0], maximo = historialCorriente[0];
    for (int i = 1; i < cantidadMuestras; i++) {
      if (historialCorriente[i] < minimo) minimo = historialCorriente[i];
      if (historialCorriente[i] > maximo) maximo = historialCorriente[i];
    }
    float rango = maximo - minimo;
    if (rango < 1.0) {
      float centro = (maximo + minimo) / 2.0;
      minimo = centro - 0.5; maximo = centro + 0.5;
    } else {
      minimo -= rango * 0.10; maximo += rango * 0.10;
    }
    if (maximo <= minimo) maximo = minimo + 1.0;
    float medio = (maximo + minimo) / 2.0;

    frameTFT.setTextColor(ST77XX_WHITE);
    imprimirEscalaCanvas(maximo, grafY);
    imprimirEscalaCanvas(medio, grafY + grafH / 2 - 3);
    imprimirEscalaCanvas(minimo, grafY + grafH - 7);
    frameTFT.setTextColor(ST77XX_GREEN); frameTFT.setCursor(1, 120); frameTFT.print("mA");
    frameTFT.drawFastVLine(ejeX, grafY, grafH, ST77XX_WHITE);

    for (int i = 0; i <= 4; i++) {
      int y = grafY + ((grafH - 1) * i / 4);
      frameTFT.drawFastHLine(grafX, y, grafW, COLOR_GRID);
    }
    frameTFT.setTextColor(COLOR_GRID);
    frameTFT.setCursor(grafX, 120); frameTFT.print("-64s");
    frameTFT.setCursor(101, 120);   frameTFT.print("0s");

    for (int i = 1; i < cantidadMuestras; i++) {
      int x1 = map(i - 1, 0, NUM_MUESTRAS - 1, grafX, grafX + grafW - 1);
      int x2 = map(i, 0, NUM_MUESTRAS - 1, grafX, grafX + grafW - 1);
      float n1 = (historialCorriente[i - 1] - minimo) / (maximo - minimo);
      float n2 = (historialCorriente[i] - minimo) / (maximo - minimo);
      int y1 = constrain(grafY + grafH - 1 - (int)(n1 * (grafH - 1)), grafY, grafY + grafH - 1);
      int y2 = constrain(grafY + grafH - 1 - (int)(n2 * (grafH - 1)), grafY, grafY + grafH - 1);
      frameTFT.drawLine(x1, y1, x2, y2, ST77XX_GREEN);
    }
  }
  frameTFT.fillCircle(123, 123, 4, hayFalla() ? ST77XX_RED : ST77XX_GREEN);
  enviarFrame();
}

void dibujarDiagnostico(bool forzar) {
  int firma = firmaDiagnostico();
  if (!forzar && firma == ultimaFirmaDiagnostico) return;
  ultimaFirmaDiagnostico = firma;

  frameTFT.fillScreen(ST77XX_BLACK);
  frameTFT.setTextWrap(true);
  frameTFT.setTextSize(1);
  frameTFT.setTextColor(ST77XX_CYAN);
  frameTFT.setCursor(2, 2);
  frameTFT.print("DIAGNOSTICO");
  frameTFT.drawFastHLine(0, 13, 128, ST77XX_WHITE);
  frameTFT.setCursor(2, 19);

  int falla = fallaActual();
  if (falla == 7) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Falla en modulo de\nmedicion de carga\nDIATEM\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("No se pueden medir I, V y P. El diagnostico del celular y WiFi siguen disponibles.");
  } else if (falla == 1) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("No esta cargando\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("El cargador, cable o pin de carga no funciona o existe una desconexion. Revisar.");
  } else if (falla == 2) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Reinicios ciclicos\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("El cargador no soporta la energia exigida, colapsa, se apaga y vuelve a encender.");
  } else if (falla == 3) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Voltaje insuficiente\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("La linea nominal de 5V permanece por debajo del nivel esperado.");
  } else if (falla == 4) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Rizado baja frec.\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("El cargador presenta fluctuaciones excesivas de tension. Posible filtrado deficiente.");
  } else if (falla == 5) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Freno termico\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("La corriente cayo bruscamente y se estabilizo en un nivel inferior.");
  } else if (falla == 6) {
    frameTFT.setTextColor(ST77XX_RED); frameTFT.println("Potencia inferior\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("El cargador esta entregando menos potencia de la que deberia o el celular tiene mas del 80% de carga.");
  } else if (finCargaDetectado) {
    frameTFT.setTextColor(ST77XX_YELLOW); frameTFT.println("Fin de carga\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("La corriente disminuye gradualmente. Compatible con fase de voltaje constante.");
  } else if (cargaRapidaDetectada) {
    frameTFT.setTextColor(ST77XX_GREEN); frameTFT.println("Carga rapida\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("Negociacion detectada: "); frameTFT.print(voltajeCargaRapida); frameTFT.print("V");
  } else {
    frameTFT.setTextColor(ST77XX_GREEN); frameTFT.println("Todo OK\n");
    frameTFT.setTextColor(ST77XX_WHITE); frameTFT.print("La carga se esta efectuando correctamente. No se detectan fallas.");
  }
  frameTFT.fillCircle(123, 123, 4, hayFalla() ? ST77XX_RED : ST77XX_GREEN);
  enviarFrame();
}

void confirmarPotencia() {
  potenciaSeleccionadaW = POTENCIAS[opcionPotencia];
  potenciaConfirmada = true;
  potenciaInsuficiente = false;
  pantallaActual = PANTALLA_MEDICION;
  idPrueba++;
  estadisticasInicializadas = false;
  cantidadMuestras = 0;
  ultimaFirmaDiagnostico = -999;
  dibujarMedicion();
}

void actualizarEstadisticas() {
  if (!estadisticasInicializadas) {
    corrienteMin = corrienteMax = corriente_mA;
    tensionMin = tensionMax = tension_V;
    potenciaMin = potenciaMax = potencia_mW;
    estadisticasInicializadas = true;
    return;
  }
  if (corriente_mA < corrienteMin) corrienteMin = corriente_mA;
  if (corriente_mA > corrienteMax) corrienteMax = corriente_mA;
  if (tension_V < tensionMin) tensionMin = tension_V;
  if (tension_V > tensionMax) tensionMax = tension_V;
  if (potencia_mW < potenciaMin) potenciaMin = potencia_mW;
  if (potencia_mW > potenciaMax) potenciaMax = potencia_mW;
}

void agregarMuestraTFT(float corriente) {
  if (cantidadMuestras < NUM_MUESTRAS) {
    historialCorriente[cantidadMuestras++] = corriente;
  } else {
    for (int i = 0; i < NUM_MUESTRAS - 1; i++) historialCorriente[i] = historialCorriente[i + 1];
    historialCorriente[NUM_MUESTRAS - 1] = corriente;
  }
}

float obtenerIAtras(int segundos) {
  int indice = hist_idx - 1 - segundos;
  while (indice < 0) indice += HIST_SIZE;
  return hist_I[indice % HIST_SIZE];
}

void guardarHistorico() {
  hist_I[hist_idx] = I_rapida_A;
  hist_idx = (hist_idx + 1) % HIST_SIZE;
  if (hist_count < HIST_SIZE) hist_count++;

  if (hist_count >= 11) {
    float caida = obtenerIAtras(10) - I_rapida_A;
    float minRec = I_rapida_A, maxRec = I_rapida_A;
    for (int s = 1; s <= 3; s++) {
      float v = obtenerIAtras(s);
      if (v < minRec) minRec = v;
      if (v > maxRec) maxRec = v;
    }
    if (caida > THROTTLE_CAIDA_A && fabsf(I_rapida_A) > THROTTLE_I_MIN_A && (maxRec - minRec) < THROTTLE_ESTABILIDAD_A) {
      throttlingDetectado = true;
    }
  }

  if (hist_count >= HIST_SIZE) {
    pendienteCarga = (I_rapida_A - obtenerIAtras(60)) / 60.0;
    finCargaDetectado = (pendienteCarga < PENDIENTE_FIN_MAX && pendienteCarga > PENDIENTE_FIN_MIN && V_rapido > 4.5);
  }
}

void analizarRipple(float voltaje, unsigned long ahora) {
  if (inicioVentanaRipple == 0) {
    inicioVentanaRipple = ahora;
    V_max_ventana = V_min_ventana = voltaje;
  }
  if (voltaje > V_max_ventana) V_max_ventana = voltaje;
  if (voltaje < V_min_ventana) V_min_ventana = voltaje;

  if (ahora - inicioVentanaRipple >= 50) {
    rippleVpp = V_max_ventana - V_min_ventana;
    if (rippleVpp > RIPPLE_MAX_VPP) {
      rippleMalas++; rippleBuenas = 0;
    } else {
      rippleBuenas++;
      if (rippleBuenas >= 5) { fallaRipple = false; rippleMalas = 0; }
    }
    if (rippleMalas >= 3) fallaRipple = true;
    V_max_ventana = V_min_ventana = voltaje;
    inicioVentanaRipple = ahora;
  }
}

void analizarRapido(float voltaje, float corrienteA, unsigned long ahora) {
  float corrienteAbs = fabsf(corrienteA);

  if (voltaje < V_NO_CARGA && corrienteAbs < I_NO_CARGA_A) {
    if (inicioNoCarga == 0) inicioNoCarga = ahora;
    if (ahora - inicioNoCarga >= TIEMPO_NO_CARGA) noCargando = true;
  } else {
    inicioNoCarga = 0; noCargando = false;
  }

  if (voltaje >= V_NO_CARGA && voltaje < V_MIN_OK) {
    if (inicioVoltajeBajo == 0) inicioVoltajeBajo = ahora;
    if (ahora - inicioVoltajeBajo >= TIEMPO_V_BAJO) voltajeBajo = true;
  } else {
    inicioVoltajeBajo = 0; voltajeBajo = false;
  }

  if (!lecturaPreviaValida) {
    V_prev = voltaje; I_prev_A = corrienteA; lecturaPreviaValida = true;
    return;
  }

  if ((V_prev - voltaje) > BOOT_CAIDA_V && voltaje < BOOT_V_FINAL && fabsf(I_prev_A) > BOOT_I_PREV_A && !bootBloqueado) {
    contadorBootloop++; bootBloqueado = true;
    if (contadorBootloop >= BOOT_EVENTOS_FALLA) fallaBootloop = true;
  }
  if (voltaje > 4.5) bootBloqueado = false;

  if ((voltaje - V_prev) > PD_SALTO_V) {
    if (voltaje >= 8.5 && voltaje <= 9.5) { cargaRapidaDetectada = true; voltajeCargaRapida = 9; }
    else if (voltaje >= 11.5 && voltaje <= 12.5) { cargaRapidaDetectada = true; voltajeCargaRapida = 12; }
    else if (voltaje >= 19.0 && voltaje <= 21.0) { cargaRapidaDetectada = true; voltajeCargaRapida = 20; }
  }
  V_prev = voltaje; I_prev_A = corrienteA;
}

void ejecutarDiagnosticos() {
  if (!inaDisponible) return;
  unsigned long ahora = millis();
  if (ahora - ultimoRipple >= INTERVALO_RIPPLE) {
    ultimoRipple = ahora;
    analizarRipple(ina226.getBusVoltage_V(), ahora);
  }
  if (ahora - ultimoDiag >= INTERVALO_DIAG) {
    ultimoDiag = ahora;
    V_rapido = ina226.getBusVoltage_V();
    I_rapida_A = ina226.getCurrent_mA() / 1000.0;
    analizarRapido(V_rapido, I_rapida_A, ahora);
  }
  if (ahora - ultimoHistorico >= INTERVALO_HIST) {
    ultimoHistorico = ahora;
    guardarHistorico();
  }
}

bool pulsador1Presionado() {
  bool lectura = digitalRead(BTN_1);
  if (lectura != btn1Anterior) debounceBtn1 = millis();
  bool evento = false;
  if (millis() - debounceBtn1 > DEBOUNCE_MS) {
    if (lectura != btn1Estable) {
      btn1Estable = lectura;
      if (btn1Estable == LOW) evento = true;
    }
  }
  btn1Anterior = lectura;
  return evento;
}

bool pulsador2Presionado() {
  bool lectura = digitalRead(BTN_2);
  if (lectura != btn2Anterior) debounceBtn2 = millis();
  bool evento = false;
  if (millis() - debounceBtn2 > DEBOUNCE_MS) {
    if (lectura != btn2Estable) {
      btn2Estable = lectura;
      if (btn2Estable == LOW) evento = true;
    }
  }
  btn2Anterior = lectura;
  return evento;
}

void controlarInterfaz() {
  bool boton1 = pulsador1Presionado();
  bool boton2 = pulsador2Presionado();

  if (pantallaActual == PANTALLA_SELECCION) {
    if (boton2) {
      opcionPotencia = (opcionPotencia + 1) % CANT_POTENCIAS;
      dibujarMenuPotencia();
    }
    if (boton1) confirmarPotencia();
    return;
  }

  if (boton2) {
    pantallaActual = PANTALLA_SELECCION;
    potenciaConfirmada = false;
    potenciaInsuficiente = false;
    ultimaFirmaDiagnostico = -999;
    dibujarMenuPotencia();
    return;
  }

  if (pantallaActual == PANTALLA_MEDICION && boton1) {
    pantallaActual = PANTALLA_DIAGNOSTICO;
    ultimaFirmaDiagnostico = -999;
    dibujarDiagnostico(true);
    return;
  }

  if (pantallaActual == PANTALLA_DIAGNOSTICO && boton1) {
    pantallaActual = PANTALLA_MEDICION;
    dibujarMedicion();
    return;
  }
}

// ======================================================
// PORTAL WEB UNIFICADO (2 PESTANAS + PDF PARCIAL/COMPLETO)
// ======================================================
const char paginaHTML[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>DIATEM</title>
<style>
  *{box-sizing:border-box;}
  body{font-family:Arial,sans-serif;background:#101214;color:#ffffff;text-align:center;margin:0;padding:15px;}
  .contenedor{max-width:820px;margin:auto;}

  /* Encabezado institucional */
  .cabecera{background:#1c1f22;border-radius:12px;padding:20px;margin-bottom:14px;text-align:center;}
  .logoUTN{width:105px;height:105px;object-fit:contain;background:#ffffff;border-radius:8px;padding:5px;}
  .utnTexto{font-size:21px;font-weight:bold;margin-top:7px;color:#ffffff;}
  h1{color:#00d9ff;margin:8px 0 5px;font-size:30px;}
  .descripcion{color:#dddddd;line-height:1.4;font-size:14px;}
  .autores{color:#ffd93d;margin-top:14px;line-height:1.55;font-size:15px;font-weight:bold;}
  #fechaInforme{font-size:12px;color:#888888;margin-top:10px;}

  /* Barra de Pestanas */
  .tabs{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-bottom:15px;}
  .tab-btn{background:#1c1f22;color:#cccccc;border:1px solid #303438;border-radius:10px;padding:13px 10px;font-size:14px;font-weight:bold;cursor:pointer;transition:0.2s;}
  .tab-btn.activa{background:#00d9ff;color:#000000;border-color:#00d9ff;}
  .tab-panel{display:none;}
  .tab-panel.activa{display:block;}

  /* Estilos Pestana 1 (Medicion Fisica) */
  .selector,.tarjeta,.grafica,.extremo,.diagnostico{background:#1c1f22;border-radius:12px;}
  .selector{padding:15px;margin-bottom:15px;}
  .selector h2{font-size:18px;margin-top:0;}
  .potenciaActual{color:#00d9ff;margin-bottom:12px;}
  .filaPotencias{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-top:8px;}
  .filaDos{display:grid;grid-template-columns:1fr 1fr;gap:8px;width:50%;margin:8px auto 0 auto;}
  .potenciaBtn{border:1px solid #777;background:#151719;color:white;padding:12px 5px;border-radius:8px;font-size:15px;cursor:pointer;}
  .potenciaBtn.seleccionada{background:#00d9ff;color:#000;border-color:#00d9ff;font-weight:bold;}
  .mediciones{display:flex;gap:10px;flex-wrap:wrap;}
  .tarjeta{padding:15px;min-width:140px;flex:1;}
  .nombre{color:#999;font-size:14px;}
  .valor{font-size:28px;font-weight:bold;margin-top:6px;}
  .corriente{color:#3cff78;} .voltaje{color:#ffd93d;} .potencia{color:#ff7070;}
  .grafica{margin-top:15px;padding:12px;}
  .tituloGrafica{font-size:17px;font-weight:bold;color:#ffffff;text-align:center;}
  .subtituloGrafica{color:#888888;font-size:12px;margin-top:4px;margin-bottom:8px;text-align:center;}
  canvas{width:100%;height:auto;display:block;background:#111315;border-radius:8px;}
  .extremos{display:flex;gap:10px;margin-top:15px;flex-wrap:wrap;}
  .extremo{padding:15px;min-width:210px;flex:1;}
  .minmax{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:10px;}
  .etiqueta{color:#777;font-size:12px;}
  .numero{font-size:16px;font-weight:bold;margin-top:4px;}
  .diagnostico{margin-top:15px;padding:20px;}
  #estadoTitulo{font-size:20px;font-weight:bold;}
  #fallaNombre{font-size:18px;font-weight:bold;margin-top:10px;}
  #fallaTexto{color:#bbb;margin-top:8px;line-height:1.5;}
  .estado{color:#666;margin-top:15px;font-size:12px;}

  /* Estilos Pestana 2 (Diagnostico App) */
  .banner{background:#1c1f22;border-radius:12px;padding:18px;margin-bottom:15px;text-align:center;border:1px solid #303438;}
  .banner-ok{border:1px solid #3cff78;}
  .banner-warn{border:1px solid #ffd93d;}
  .banner-alert{border:1px solid #ff7070;}
  .banner-title{font-size:20px;font-weight:bold;margin-bottom:6px;}
  .banner-desc{font-size:14px;color:#bbbbbb;line-height:1.5;}
  .sec-title{margin:20px 0 10px;text-align:left;font-size:13px;font-weight:bold;color:#00d9ff;text-transform:uppercase;letter-spacing:0.8px;border-bottom:1px solid #303438;padding-bottom:6px;}
  .grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(170px,1fr));gap:10px;text-align:left;}
  .card{background:#1c1f22;border-radius:12px;padding:14px;}
  .card-title{font-size:11px;color:#999999;text-transform:uppercase;letter-spacing:0.4px;}
  .card-val{font-size:16px;font-weight:bold;color:#00d9ff;margin-top:6px;word-break:break-word;}
  .card-help{font-size:11.5px;color:#888888;margin-top:5px;line-height:1.35;}
  .ok{color:#3cff78;} .warn{color:#ffd93d;} .alert{color:#ff7070;}
  .badge{display:inline-block;padding:4px 12px;border-radius:8px;font-size:12px;font-weight:bold;margin-top:7px;}
  .b-pass{background:rgba(60,255,120,0.14);color:#3cff78;border:1px solid #3cff78;}
  .b-fail{background:rgba(255,112,112,0.14);color:#ff7070;border:1px solid #ff7070;}
  .b-pend{background:#151719;color:#999999;border:1px solid #555555;}
  .chart-box{margin-top:12px;background:#1c1f22;border-radius:12px;padding:14px;text-align:left;}
  #graficaCarga{height:220px;margin-top:8px;}
  .legend{font-size:11.5px;color:#999999;margin-top:8px;display:flex;gap:16px;flex-wrap:wrap;justify-content:center;}
  .dot{display:inline-block;width:10px;height:10px;border-radius:2px;margin-right:5px;vertical-align:middle;}
  .sesiones{margin-top:10px;display:flex;flex-wrap:wrap;gap:6px;justify-content:center;}
  .sesion-pill{background:#151719;border:1px solid #3cff78;color:#ffffff;padding:5px 10px;border-radius:8px;font-size:12px;}
  .pie-wrap{display:flex;align-items:center;gap:12px;margin-top:8px;}
  .pie-canvas{width:84px !important;height:84px !important;background:transparent !important;border:none !important;margin:0 !important;flex-shrink:0;}
  .pie-info{font-size:12.5px;line-height:1.55;color:#dddddd;}
  #espera{color:#999999;font-style:italic;margin:25px 0;background:#1c1f22;border-radius:12px;padding:24px;}

  /* Botones Descargar PDF */
  .pdf-footer{margin:24px 0 12px;display:flex;gap:10px;justify-content:center;flex-wrap:wrap;}
  .btn-pdf{display:inline-block;background:#00d9ff;color:#000000;padding:12px 20px;border-radius:8px;font-weight:bold;font-size:14px;border:none;cursor:pointer;}
  .btn-pdf-full{background:#ffd93d;color:#000000;}
  .btn-pdf:active{opacity:0.85;}
  .print-module-title{display:none;}

  @media print {
    body{background:#ffffff;color:#111111;padding:0;}
    .tabs,.pdf-footer,#espera,.selector{display:none !important;}
    .tab-panel{display:none !important;}
    .tab-panel.activa{display:block !important;}
    body.print-completo .tab-panel{display:block !important;}
    body.print-completo .print-module-title{
      display:block !important;font-size:15px;font-weight:bold;color:#000000;
      border-bottom:2px solid #000000;padding-bottom:4px;margin:22px 0 12px;
      text-align:left;text-transform:uppercase;
    }
    .cabecera,.tarjeta,.grafica,.extremo,.diagnostico,.card,.banner,.chart-box{
      background:#ffffff !important;border:1px solid #cccccc !important;color:#111111 !important;break-inside:avoid;
    }
    .utnTexto,h1,.descripcion,.autores,.banner-desc,.card-val,.sesion-pill,.pie-info,.tituloGrafica,.numero,.valor,#fallaNombre,#fallaTexto{color:#111111 !important;}
    .card-title,.card-help,.legend,.subtituloGrafica,#fechaInforme,.nombre,.etiqueta,.estado{color:#444444 !important;}
    .sec-title{color:#111111 !important;border-bottom:1px solid #cccccc !important;}
    .sesion-pill{background:#f0fff4 !important;border-color:#1a7f37 !important;}
    .ok,.corriente{color:#1a7f37 !important;} .warn,.voltaje{color:#9a6700 !important;} .alert,.potencia{color:#cf222e !important;}
    canvas{background:#ffffff !important;border:1px solid #dddddd;}
  }
</style>
</head>
<body>
<div class="contenedor">

  <!-- ENCABEZADO INSTITUCIONAL -->
  <div class="cabecera">
    <img class="logoUTN" alt="Logo UTN"
      src="data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAIAAAACAAQAAAADrRVxmAAABuElEQVR42s2VPXLbQAyFP6w4MQvPhKU78wg5Ao+Sm5i+iY+yvoGPoHQuNRkXLCgiBbB/jFnaIxWa3ae3eFhgHyRK+wncDPAsA1eRmT/SfYPsOQNLgkx2OjwSM7AeqvQQYGSz7Xych7VCEzD4bxsM6ci8V4lFPEDvt1hgTIxL/iJA57c7w5QYaw4EqhvICk+AqhpDZ7hmWTH6h61QVeAeJjipKqqa8zx5jKkqKQEYq/q09RgcGPYF6tNmdKBLwASIgqZA6gzxveSKzVX1AiWze7++qtWKR03X74sqomQZzTGkiNR9+UEOalEfVVVVFODa1c0GThHucnavIjLCnYjYC4qWwl9r2A3Z9DYBq7qe4aetnPECHzVjBXhS9YfbNMqOvAG8k7tvfZYty15b3+ZhMO0HSpkwbwa8Z8Dtt2YVf7myOUOrl02wsVAmSqhHUHRgqSdbyFPAFyEl9GkJFwdiAtbG6r+Ls4Ff8GAJBUswQldMaJc5ZZWtWHFOjK5YMcAKD2652CQ2JMbifrSJF0q9u8S4NLO2fR+XQ9+29TgndGY5enTdvtk7Rvz/SF8VtT4yfpkb5Fb/5v8B63OsuVerAnQAAAAASUVORK5CYII=">
    <div class="utnTexto">UTN - FRT</div>
    <h1>DIATEM</h1>
    <div class="descripcion">Diagnóstico Integral y Análisis Electrónico de Terminales Móviles</div>
    <div class="autores">
      Gómez Juárez Gabriela Carolina<br>
      Navarro Franco Emmanuel
    </div>
    <div id="fechaInforme"></div>
  </div>

  <!-- SELECTOR DE PESTANAS -->
  <div class="tabs">
    <button id="btnTabFisica" class="tab-btn activa" onclick="cambiarTab('fisica')">⚡ Medición Física (Cargador)</button>
    <button id="btnTabApp" class="tab-btn" onclick="cambiarTab('app')">📱 Diagnóstico del Equipo (App)</button>
  </div>

  <!-- ================================================= -->
  <!-- PESTANA 1: MEDICION FISICA (INA226)               -->
  <!-- ================================================= -->
  <div id="tabFisica" class="tab-panel activa">
    <div class="print-module-title">Módulo 1: Medición Física (Cargador)</div>

    <div class="selector">
      <h2>Seleccione la potencia de su cargador</h2>
      <div id="potenciaActual" class="potenciaActual">Potencia seleccionada: ---</div>
      <div class="filaPotencias">
        <button id="p0" class="potenciaBtn" onclick="elegirPotencia(0)">5W</button>
        <button id="p1" class="potenciaBtn" onclick="elegirPotencia(1)">10W</button>
        <button id="p2" class="potenciaBtn" onclick="elegirPotencia(2)">12W</button>
        <button id="p3" class="potenciaBtn" onclick="elegirPotencia(3)">15W</button>
      </div>
      <div class="filaPotencias">
        <button id="p4" class="potenciaBtn" onclick="elegirPotencia(4)">18W</button>
        <button id="p5" class="potenciaBtn" onclick="elegirPotencia(5)">20W</button>
        <button id="p6" class="potenciaBtn" onclick="elegirPotencia(6)">25W</button>
        <button id="p7" class="potenciaBtn" onclick="elegirPotencia(7)">30W</button>
      </div>
      <div class="filaPotencias">
        <button id="p8" class="potenciaBtn" onclick="elegirPotencia(8)">33W</button>
        <button id="p9" class="potenciaBtn" onclick="elegirPotencia(9)">45W</button>
        <button id="p10" class="potenciaBtn" onclick="elegirPotencia(10)">65W</button>
        <button id="p11" class="potenciaBtn" onclick="elegirPotencia(11)">67W</button>
      </div>
      <div class="filaDos">
        <button id="p12" class="potenciaBtn" onclick="elegirPotencia(12)">120W</button>
        <button id="p13" class="potenciaBtn" onclick="elegirPotencia(13)">No sé</button>
      </div>
    </div>

    <div class="mediciones">
      <div class="tarjeta"><div class="nombre">Corriente</div><div class="valor corriente"><span id="corriente">---</span> mA</div></div>
      <div class="tarjeta"><div class="nombre">Tensión</div><div class="valor voltaje"><span id="voltaje">---</span> V</div></div>
      <div class="tarjeta"><div class="nombre">Potencia</div><div class="valor potencia"><span id="potencia">---</span> W</div></div>
    </div>

    <div class="grafica">
      <div class="tituloGrafica">Monitoreo eléctrico de la carga</div>
      <div class="subtituloGrafica">Corriente instantánea medida en miliamperios (mA)</div>
      <canvas id="grafico" width="650" height="300"></canvas>
    </div>

    <div class="extremos">
      <div class="extremo">
        <div class="corriente">Corriente</div>
        <div class="minmax">
          <div><div class="etiqueta">Mínimo</div><div class="numero"><span id="corrienteMin">---</span> mA</div></div>
          <div><div class="etiqueta">Máximo</div><div class="numero"><span id="corrienteMax">---</span> mA</div></div>
          <div><div class="etiqueta">1% Low</div><div class="numero"><span id="corrienteLow">---</span> mA</div></div>
        </div>
      </div>
      <div class="extremo">
        <div class="voltaje">Tensión</div>
        <div class="minmax">
          <div><div class="etiqueta">Mínimo</div><div class="numero"><span id="tensionMin">---</span> V</div></div>
          <div><div class="etiqueta">Máximo</div><div class="numero"><span id="tensionMax">---</span> V</div></div>
          <div><div class="etiqueta">1% Low</div><div class="numero"><span id="tensionLow">---</span> V</div></div>
        </div>
      </div>
      <div class="extremo">
        <div class="potencia">Potencia</div>
        <div class="minmax">
          <div><div class="etiqueta">Mínimo</div><div class="numero"><span id="potenciaMin">---</span> W</div></div>
          <div><div class="etiqueta">Máximo</div><div class="numero"><span id="potenciaMax">---</span> W</div></div>
          <div><div class="etiqueta">1% Low</div><div class="numero"><span id="potenciaLow">---</span> W</div></div>
        </div>
      </div>
    </div>

    <div id="diagnosticoActual" class="diagnostico">
      <div id="estadoTitulo">Analizando...</div>
      <div id="fallaNombre"></div>
      <div id="fallaTexto"></div>
    </div>

    <div class="estado">
      Gráfica: últimos 60 segundos.<br>
      1% Low: promedio del 1% de las muestras más bajas.
    </div>

    <div class="pdf-footer">
      <button class="btn-pdf" onclick="imprimirPDF(false)">Descargar PDF (Medición Física)</button>
      <button class="btn-pdf btn-pdf-full" onclick="imprimirPDF(true)">Descargar PDF Completo</button>
    </div>
  </div>

  <!-- ================================================= -->
  <!-- PESTANA 2: DIAGNOSTICO DEL EQUIPO (APP ANDROID)   -->
  <!-- ================================================= -->
  <div id="tabApp" class="tab-panel">
    <div id="espera">Esperando telemetría desde la app DIATEM...</div>

    <div id="dashboard" style="display:none;">
      <div class="print-module-title">Módulo 2: Diagnóstico del Equipo (App)</div>

      <div id="semaforo" class="banner banner-ok">
        <div id="semTitulo" class="banner-title ok">Analizando...</div>
        <div id="semDesc" class="banner-desc">-</div>
      </div>

      <div class="grid">
        <div class="card" style="grid-column:1/-1;">
          <div class="card-title">Equipo analizado</div>
          <div id="valModelo" class="card-val" style="font-size:18px;">-</div>
          <div id="valModeloHelp" class="card-help">-</div>
        </div>
      </div>

      <div class="sec-title">1. Pruebas manuales y verificación de hardware</div>
      <div class="grid">
        <div class="card"><div class="card-title">Pantalla fantasma (10s)</div><div id="pmFantasma"></div><div id="pmFantasmaDet" class="card-help">Prueba automática en reposo.</div></div>
        <div class="card"><div class="card-title">Sonido (Parlante)</div><div id="pmSonido"></div><div class="card-help">Emisión de tono de prueba.</div></div>
        <div class="card"><div class="card-title">Micrófono (Auto)</div><div id="pmMic"></div><div class="card-help">Detección automática de voz.</div></div>
        <div class="card"><div class="card-title">Vibrador</div><div id="pmVib"></div><div class="card-help">Pulso de vibración motor.</div></div>
        <div class="card"><div class="card-title">Cámara</div><div id="pmCam"></div><div class="card-help">Enfoque y disparo de cámara.</div></div>
        <div class="card"><div class="card-title">Linterna (Flash LED)</div><div id="pmLinterna"></div><div class="card-help">Encendido de flash trasero.</div></div>
        <div class="card"><div class="card-title">Botones físicos</div><div id="pmBotones"></div><div class="card-help">Teclas de volumen y encendido (Power).</div></div>
        <div class="card"><div class="card-title">Colores LCD</div><div id="pmColores"></div><div class="card-help">Píxeles, manchas o líneas.</div></div>
      </div>

      <div class="sec-title">2. Batería y desgaste</div>
      <div class="grid">
        <div class="card"><div class="card-title">Batería original</div><div id="valBatOriginal" class="card-val ok">-</div><div class="card-help">Autenticación oficial o sin rechazo.</div></div>
        <div class="card"><div class="card-title">Salud estimada (BSOH)</div><div id="valBSOH" class="card-val ok">-</div><div class="card-help">Vida útil restante de la celda.</div></div>
        <div class="card"><div class="card-title">Capacidad relativa (ASOC)</div><div id="valASOC" class="card-val ok">-</div><div class="card-help">Medición interna del sistema.</div></div>
        <div class="card"><div class="card-title">Ciclos de carga</div><div id="valCiclos" class="card-val">-</div><div class="card-help">Cargas completas equivalentes.</div></div>
        <div class="card"><div class="card-title">Primer uso registrado</div><div id="valPrimerUso" class="card-val">-</div><div class="card-help">Fecha inicial de la batería.</div></div>
        <div class="card"><div class="card-title">Cuidado de carga</div><div id="valProteccion" class="card-val">-</div><div class="card-help">Protección de batería activa.</div></div>
        <div class="card" style="grid-column:1/-1;"><div class="card-title">Código o serie de batería</div><div id="valSerie" class="card-val" style="font-size:13px;">-</div></div>
      </div>

      <div class="sec-title">3. Pin de carga, energía e historial de carga</div>
      <div class="grid">
        <div class="card" style="grid-column:1/-1;"><div class="card-title">Suciedad en pin de carga</div><div id="valDiagPin" class="card-val ok">-</div><div id="valPinHelp" class="card-help">-</div></div>
        <div class="card"><div class="card-title">Voltaje / Corriente</div><div id="valVI" class="card-val warn">-</div></div>
        <div class="card"><div class="card-title">Temperatura (Act / Máx)</div><div id="valTemp" class="card-val warn">-</div></div>
        <div class="card"><div class="card-title">Pico corriente carga</div><div id="valMaxCurr" class="card-val ok">-</div></div>
        <div class="card"><div class="card-title">Protocolo / Cable</div><div id="valProtocolo" class="card-val">-</div></div>
        <div class="card"><div class="card-title">Rebotes USB / DCErr / UV</div><div id="valErrUsb" class="card-val">-</div></div>
      </div>

      <div class="chart-box">
        <div class="tituloGrafica">Historial de carga y descarga</div>
        <div class="subtituloGrafica">Nivel de batería (%) por horario — últimos 5 días registrados</div>
        <canvas id="graficaCarga" width="800" height="220"></canvas>
        <div class="legend">
          <span><span class="dot" style="background:rgba(60,255,120,0.35);border:1px solid #3cff78;"></span>Franja verde: Equipo cargando</span>
          <span><span class="dot" style="background:#00d9ff;"></span>Línea celeste: Nivel de batería (%)</span>
        </div>
        <div id="listaSesiones" class="sesiones"></div>
      </div>

      <div class="sec-title">4. Conectividad y señal</div>
      <div class="grid">
        <div class="card" style="grid-column:1/-1;"><div class="card-title">Módem celular (Banda base)</div><div id="valBaseband" class="card-val" style="font-size:13px;">-</div></div>
        <div class="card"><div class="card-title">Wi-Fi (Señal / Banda)</div><div id="valWifi" class="card-val">-</div></div>
        <div class="card"><div class="card-title">SIM / Operadora</div><div id="valSim" class="card-val">-</div></div>
        <div class="card"><div class="card-title">Red móvil / Bluetooth</div><div id="valRedBt" class="card-val">-</div></div>
      </div>

      <div class="sec-title">5. Seguridad, memoria, sistema y sensores</div>
      <div class="grid">
        <div class="card" style="grid-column:span 2;">
          <div class="card-title">Memoria RAM (Usada vs. Libre)</div>
          <div class="pie-wrap">
            <canvas id="pieRAM" class="pie-canvas" width="84" height="84"></canvas>
            <div id="valRAM" class="pie-info">-</div>
          </div>
        </div>
        <div class="card" style="grid-column:span 2;">
          <div class="card-title">Almacenamiento Interno (Usado vs. Libre)</div>
          <div class="pie-wrap">
            <canvas id="pieStorage" class="pie-canvas" width="84" height="84"></canvas>
            <div id="valStorage" class="pie-info">-</div>
          </div>
        </div>
        <div class="card"><div class="card-title">Teléfono ruteado</div><div id="valRuteado" class="card-val ok">-</div></div>
        <div class="card"><div class="card-title">Bootloader / Knox</div><div id="valBoot" class="card-val ok">-</div></div>
        <div class="card"><div class="card-title">Pantalla (Resolución)</div><div id="valRes" class="card-val">-</div></div>
        <div class="card"><div class="card-title">Tiempo encendido</div><div id="valUptime" class="card-val">-</div></div>
        <div class="card"><div class="card-title">Modos (Avión / GPS / Ahorro)</div><div id="valModos" class="card-val" style="font-size:12px;">-</div></div>
        <div class="card"><div class="card-title">Sensores I2C</div><div id="valSensores" class="card-val ok">-</div></div>
      </div>

      <div class="pdf-footer">
        <button class="btn-pdf" onclick="imprimirPDF(false)">Descargar PDF (Diagnóstico App)</button>
        <button class="btn-pdf btn-pdf-full" onclick="imprimirPDF(true)">Descargar PDF Completo</button>
      </div>
    </div>
  </div>

</div>

<script>
// ================= NAVEGACION DE PESTANAS =================
function cambiarTab(cual) {
  document.getElementById('tabFisica').classList.toggle('activa', cual === 'fisica');
  document.getElementById('tabApp').classList.toggle('activa', cual === 'app');
  document.getElementById('btnTabFisica').classList.toggle('activa', cual === 'fisica');
  document.getElementById('btnTabApp').classList.toggle('activa', cual === 'app');
  if (cual === 'app') chequearApp();
}

function imprimirPDF(completo) {
  document.getElementById('fechaInforme').innerText = 'Fecha de emisión: ' + new Date().toLocaleString();
  if (completo) {
    document.body.classList.add('print-completo');
  } else {
    document.body.classList.remove('print-completo');
  }
  window.print();
  setTimeout(function() { document.body.classList.remove('print-completo'); }, 500);
}
window.onafterprint = function() { document.body.classList.remove('print-completo'); };

// ================= LOGICA PESTANA 1 (INA226) =================
const intervalo = 500;
const maxMuestras = 120;
let datosCorriente = [];
let historialLowCorriente = [], historialLowTension = [], historialLowPotencia = [];
let ultimoIdPrueba = -1;

const canvasFis = document.getElementById("grafico");
const ctxFis = canvasFis.getContext("2d");

function elegirPotencia(indice) {
  fetch("/potencia?i=" + indice).then(() => actualizarDatosFisicos());
}

function actualizarSelector(indice, potencia) {
  for (let i = 0; i < 14; i++) {
    const boton = document.getElementById("p" + i);
    boton.classList.remove("seleccionada");
    if (i === indice) boton.classList.add("seleccionada");
  }
  const texto = document.getElementById("potenciaActual");
  texto.innerHTML = (potencia < 0) ? "Potencia seleccionada: No sé" : ("Potencia seleccionada: " + potencia + " W");
}

function resetHistorial() {
  datosCorriente = [];
  historialLowCorriente = [];
  historialLowTension = [];
  historialLowPotencia = [];
}

function calcular1Low(datos) {
  if (datos.length === 0) return 0;
  const ordenados = [...datos].sort((a, b) => a - b);
  const cantidad = Math.max(1, Math.ceil(ordenados.length * 0.01));
  let suma = 0;
  for (let i = 0; i < cantidad; i++) suma += ordenados[i];
  return suma / cantidad;
}

function dibujarGraficaFisica() {
  const w = canvasFis.width, h = canvasFis.height;
  const margenIzq = 60, margenDer = 15, margenSup = 30, margenInf = 35;
  const ancho = w - margenIzq - margenDer, alto = h - margenSup - margenInf;

  ctxFis.fillStyle = "#111315";
  ctxFis.fillRect(0, 0, w, h);
  ctxFis.fillStyle = "#3cff78";
  ctxFis.font = "12px Arial";
  ctxFis.fillText("Corriente [mA]", 6, 16);

  if (datosCorriente.length === 0) return;

  let minimo = Math.min(...datosCorriente), maximo = Math.max(...datosCorriente);
  if (minimo > 0) minimo = 0;
  if (maximo < 0) maximo = 0;
  if (maximo === minimo) { maximo += 1; minimo -= 1; }
  const margen = (maximo - minimo) * 0.10;
  maximo += margen; minimo -= margen;

  ctxFis.strokeStyle = "#303438";
  ctxFis.lineWidth = 1;
  ctxFis.fillStyle = "#888";
  ctxFis.font = "12px Arial";

  for (let i = 0; i <= 5; i++) {
    const y = margenSup + (alto / 5) * i;
    ctxFis.beginPath(); ctxFis.moveTo(margenIzq, y); ctxFis.lineTo(w - margenDer, y); ctxFis.stroke();
    const valor = maximo - ((maximo - minimo) / 5) * i;
    ctxFis.fillText(valor.toFixed(1), 8, y + 4);
  }

  ctxFis.fillStyle = "#777";
  ctxFis.fillText("-60 s", margenIzq, h - 8);
  ctxFis.fillText("-30 s", margenIzq + ancho / 2 - 15, h - 8);
  ctxFis.fillText("ahora", w - margenDer - 35, h - 8);

  ctxFis.strokeStyle = "#3cff78";
  ctxFis.lineWidth = 3;
  ctxFis.beginPath();
  for (let i = 0; i < datosCorriente.length; i++) {
    const x = margenIzq + (i / (maxMuestras - 1)) * ancho;
    const normalizado = (datosCorriente[i] - minimo) / (maximo - minimo);
    const y = margenSup + alto - normalizado * alto;
    if (i === 0) ctxFis.moveTo(x, y); else ctxFis.lineTo(x, y);
  }
  ctxFis.stroke();
}

function mostrarDiagnosticoFisico(codigo) {
  const caja = document.getElementById("diagnosticoActual");
  const titulo = document.getElementById("estadoTitulo");
  const nombre = document.getElementById("fallaNombre");
  const texto = document.getElementById("fallaTexto");

  if (codigo === 0) {
    titulo.innerHTML = "● TODO OK"; titulo.style.color = "#3cff78"; nombre.innerHTML = "";
    texto.innerHTML = "La carga se está efectuando de manera correcta. No se detectan fallas en este momento.";
    caja.style.border = "1px solid #3cff78"; return;
  }
  titulo.innerHTML = "● FALLA DETECTADA"; titulo.style.color = "#ff7070"; caja.style.border = "1px solid #ff7070";

  if (codigo === 1) {
    nombre.innerHTML = "No está cargando";
    texto.innerHTML = "El cargador, cable o pin de carga del celular no está funcionando o existe una desconexión. Revisar conexiones.";
  } else if (codigo === 2) {
    nombre.innerHTML = "Reinicios Cíclicos (Bootloop)";
    texto.innerHTML = "El cargador no soporta la energía exigida y colapsa, apagándose y volviendo a encender.";
  } else if (codigo === 3) {
    nombre.innerHTML = "Voltaje insuficiente";
    texto.innerHTML = "La alimentación nominal de 5 V permanece por debajo del nivel esperado.";
  } else if (codigo === 4) {
    nombre.innerHTML = "Rizado de Baja Frecuencia";
    texto.innerHTML = "El cargador presenta fluctuaciones excesivas de tensión. Puede existir filtrado deficiente.";
  } else if (codigo === 5) {
    nombre.innerHTML = "Freno Térmico (Throttling)";
    texto.innerHTML = "Se detectó una reducción brusca de corriente seguida de un nivel inferior estable.";
  } else if (codigo === 6) {
    nombre.innerHTML = "Potencia inferior a la seleccionada";
    texto.innerHTML = "El cargador está entregando menos potencia de la que debería o el celular tiene más del 80% de carga.";
  } else if (codigo === 7) {
    nombre.innerHTML = "Falla en el módulo de medición de carga de DIATEM";
    texto.innerHTML = "El módulo de medición de carga no está disponible. No es posible medir corriente, tensión ni potencia. El diagnóstico del celular, la red Wi-Fi y el portal siguen disponibles. Revisar el módulo de medición.";
  }
}

function actualizarDatosFisicos() {
  fetch("/datos?t=" + Date.now(), { cache: "no-store" })
    .then(r => r.json())
    .then(data => {
      if (ultimoIdPrueba !== data.idPrueba) { ultimoIdPrueba = data.idPrueba; resetHistorial(); }
      if (data.inaDisponible === false) {
        ["corriente","voltaje","potencia","corrienteMin","corrienteMax","corrienteLow",
         "tensionMin","tensionMax","tensionLow","potenciaMin","potenciaMax","potenciaLow"]
          .forEach(id => document.getElementById(id).textContent = "---");
        actualizarSelector(data.opcionPotencia, data.potenciaSeleccionada);
        mostrarDiagnosticoFisico(7);
        datosCorriente = [];
        dibujarGraficaFisica();
        return;
      }
      document.getElementById("corriente").innerHTML = data.corriente.toFixed(2);
      document.getElementById("voltaje").innerHTML = data.voltaje.toFixed(3);
      document.getElementById("potencia").innerHTML = (data.potencia / 1000.0).toFixed(3);
      document.getElementById("corrienteMin").innerHTML = data.corrienteMin.toFixed(2);
      document.getElementById("corrienteMax").innerHTML = data.corrienteMax.toFixed(2);
      document.getElementById("tensionMin").innerHTML = data.tensionMin.toFixed(3);
      document.getElementById("tensionMax").innerHTML = data.tensionMax.toFixed(3);
      document.getElementById("potenciaMin").innerHTML = (data.potenciaMin / 1000.0).toFixed(3);
      document.getElementById("potenciaMax").innerHTML = (data.potenciaMax / 1000.0).toFixed(3);

      historialLowCorriente.push(data.corriente);
      historialLowTension.push(data.voltaje);
      historialLowPotencia.push(data.potencia / 1000.0);
      if (historialLowCorriente.length > 7200) {
        historialLowCorriente.shift(); historialLowTension.shift(); historialLowPotencia.shift();
      }
      document.getElementById("corrienteLow").innerHTML = calcular1Low(historialLowCorriente).toFixed(2);
      document.getElementById("tensionLow").innerHTML = calcular1Low(historialLowTension).toFixed(3);
      document.getElementById("potenciaLow").innerHTML = calcular1Low(historialLowPotencia).toFixed(3);

      actualizarSelector(data.opcionPotencia, data.potenciaSeleccionada);
      mostrarDiagnosticoFisico(data.falla);

      datosCorriente.push(data.corriente);
      if (datosCorriente.length > maxMuestras) datosCorriente.shift();
      dibujarGraficaFisica();
    }).catch(e => console.log(e));
}

// ================= LOGICA PESTANA 2 (APP ANDROID) =================
var ultimoJsonStr = '';

function badgeHTML(estado) {
  var e = estado || 'PENDIENTE';
  var cls = e === 'PASS' ? 'b-pass' : (e === 'FAIL' ? 'b-fail' : 'b-pend');
  return '<span class="badge ' + cls + '">' + e + '</span>';
}

function nivelSalud(pct) {
  var n = parseFloat(pct);
  if (isNaN(n)) return 'Sin dato';
  if (n >= 90) return 'Excelente';
  if (n >= 80) return 'Buena';
  return 'Con desgaste';
}

function dibujarGraficaApp(puntos) {
  var canvas = document.getElementById('graficaCarga');
  var ctx = canvas.getContext('2d');
  var w = canvas.width, h = canvas.height;
  ctx.clearRect(0, 0, w, h);

  var contSesiones = document.getElementById('listaSesiones');
  contSesiones.innerHTML = '';

  if (!puntos || puntos.length < 2) {
    ctx.fillStyle = '#888888';
    ctx.font = '14px Arial';
    ctx.fillText('Sin suficientes muestras en los logs de carga para graficar.', 20, h / 2);
    return;
  }

  var padL = 44, padR = 20, padT = 22, padB = 30;
  var gw = w - padL - padR, gh = h - padT - padB;
  var pasoX = gw / (puntos.length - 1);

  for (var i = 0; i < puntos.length; i++) {
    if (puntos[i].chg === 1) {
      var xIni = padL + i * pasoX;
      var ancho = (i < puntos.length - 1) ? pasoX + 1 : 6;
      ctx.fillStyle = 'rgba(60, 255, 120, 0.20)';
      ctx.fillRect(xIni, padT, ancho, gh);
    }
  }

  ctx.strokeStyle = '#303438';
  ctx.lineWidth = 1;
  ctx.fillStyle = '#888888';
  ctx.font = '11px Arial';
  [0, 25, 50, 75, 100].forEach(function(val) {
    var y = padT + gh - (val / 100) * gh;
    ctx.beginPath(); ctx.moveTo(padL, y); ctx.lineTo(w - padR, y); ctx.stroke();
    ctx.fillText(val + '%', 6, y + 4);
  });

  ctx.lineWidth = 3;
  for (var j = 1; j < puntos.length; j++) {
    var x1 = padL + (j - 1) * pasoX;
    var y1 = padT + gh - (Math.min(100, Math.max(0, puntos[j - 1].soc)) / 100) * gh;
    var x2 = padL + j * pasoX;
    var y2 = padT + gh - (Math.min(100, Math.max(0, puntos[j].soc)) / 100) * gh;
    ctx.strokeStyle = (puntos[j].chg === 1) ? '#3cff78' : '#00d9ff';
    ctx.beginPath(); ctx.moveTo(x1, y1); ctx.lineTo(x2, y2); ctx.stroke();
  }

  ctx.fillStyle = '#888888';
  ctx.font = '11px Arial';
  var marcas = Math.min(6, puntos.length);
  for (var m = 0; m < marcas; m++) {
    var idx = Math.round(m * (puntos.length - 1) / (marcas - 1));
    var xm = padL + idx * pasoX;
    ctx.fillText(puntos[idx].t || '', Math.max(padL, xm - 24), h - 8);
  }

  var sesiones = [], enCarga = false, sesionActual = null;
  for (var k = 0; k < puntos.length; k++) {
    if (puntos[k].chg === 1) {
      if (!enCarga) {
        enCarga = true;
        sesionActual = { inicio: puntos[k].t, fin: puntos[k].t, socIni: puntos[k].soc, socFin: puntos[k].soc };
      } else {
        sesionActual.fin = puntos[k].t; sesionActual.socFin = puntos[k].soc;
      }
    } else if (enCarga) {
      sesiones.push(sesionActual); enCarga = false; sesionActual = null;
    }
  }
  if (enCarga && sesionActual) sesiones.push(sesionActual);

  if (sesiones.length === 0) {
    contSesiones.innerHTML = '<span class="card-help">No se registraron períodos de carga en las últimas muestras.</span>';
  } else {
    sesiones.forEach(function(s) {
      var pill = document.createElement('div');
      pill.className = 'sesion-pill';
      pill.innerText = '⚡ ' + s.inicio + ' a ' + s.fin + ' → cargó de ' + s.socIni + '% hasta ' + s.socFin + '%';
      contSesiones.appendChild(pill);
    });
  }
}

function dibujarTorta(canvasId, usado, total, colorUsado, colorLibre) {
  var canvas = document.getElementById(canvasId);
  if (!canvas || !total || total <= 0) return;
  var ctx = canvas.getContext('2d');
  var cx = canvas.width / 2, cy = canvas.height / 2, r = 36;
  ctx.clearRect(0, 0, canvas.width, canvas.height);

  var pctUsado = Math.min(1, Math.max(0, usado / total));
  var angUsado = pctUsado * 2 * Math.PI;

  ctx.beginPath(); ctx.moveTo(cx, cy);
  ctx.arc(cx, cy, r, -Math.PI / 2, -Math.PI / 2 + angUsado);
  ctx.closePath(); ctx.fillStyle = colorUsado; ctx.fill();

  ctx.beginPath(); ctx.moveTo(cx, cy);
  ctx.arc(cx, cy, r, -Math.PI / 2 + angUsado, 1.5 * Math.PI);
  ctx.closePath(); ctx.fillStyle = colorLibre; ctx.fill();

  ctx.beginPath(); ctx.arc(cx, cy, 20, 0, 2 * Math.PI);
  ctx.fillStyle = '#1c1f22'; ctx.fill();
  ctx.fillStyle = '#ffffff'; ctx.font = 'bold 11px Arial';
  ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
  ctx.fillText(Math.round(pctUsado * 100) + '%', cx, cy);
}

function chequearApp() {
  fetch('/api/datos?t=' + Date.now(), { cache: 'no-store' }).then(r => r.text()).then(txt => {
    if (txt === ultimoJsonStr) return;
    var d = JSON.parse(txt);
    if (!d.modelo) return;
    ultimoJsonStr = txt;

    document.getElementById('espera').style.display = 'none';
    document.getElementById('dashboard').style.display = 'block';
    document.getElementById('fechaInforme').innerText = 'Fecha de emisión: ' + new Date().toLocaleString();

    var b = d.bateria || {}, u = d.puerto_carga || {}, c = d.conectividad || {}, p = d.placa_sistema || {}, pm = d.pruebas_manuales || {};

    document.getElementById('pmFantasma').innerHTML = badgeHTML(pm.pantalla_fantasma);
    document.getElementById('pmFantasmaDet').innerText = 'Eventos sin estímulo: ' + (pm.eventos_fantasma || 0);
    document.getElementById('pmSonido').innerHTML = badgeHTML(pm.sonido);
    document.getElementById('pmMic').innerHTML = badgeHTML(pm.microfono);
    document.getElementById('pmVib').innerHTML = badgeHTML(pm.vibrador);
    document.getElementById('pmCam').innerHTML = badgeHTML(pm.camara);
    document.getElementById('pmLinterna').innerHTML = badgeHTML(pm.linterna);
    document.getElementById('pmBotones').innerHTML = badgeHTML(pm.botones_fisicos);
    document.getElementById('pmColores').innerHTML = badgeHTML(pm.colores_lcd);

    var hayFallaManual = (pm.pantalla_fantasma === 'FAIL' || pm.sonido === 'FAIL' || pm.microfono === 'FAIL' ||
                          pm.vibrador === 'FAIL' || pm.camara === 'FAIL' || pm.linterna === 'FAIL' ||
                          pm.botones_fisicos === 'FAIL' || pm.colores_lcd === 'FAIL');

    var batOrig = b.bateria_original || 'N/A', sucPin = u.suciedad_pin_carga || 'No', ruteado = p.telefono_ruteado || 'No';
    var bsohVal = b.salud_bsoh || 'N/A', ciclosVal = b.ciclos_enteros || 'N/A';
    var fallaModem = (c.baseband && c.baseband.indexOf('FALLO') !== -1);

    var sem = document.getElementById('semaforo'), semTit = document.getElementById('semTitulo'), semDesc = document.getElementById('semDesc');
    if (hayFallaManual || sucPin === 'Sí' || ruteado === 'Sí' || batOrig === 'No' || fallaModem) {
      sem.className = 'banner banner-alert'; semTit.className = 'banner-title alert';
      semTit.innerText = '● FALLA DETECTADA';
      semDesc.innerText = 'Hay al menos una prueba manual en FAIL o una alerta técnica que requiere revisión.';
    } else if (parseFloat(u.temp_maxima) >= 42 || (!isNaN(parseFloat(bsohVal)) && parseFloat(bsohVal) < 80)) {
      sem.className = 'banner banner-warn'; semTit.className = 'banner-title warn';
      semTit.innerText = '● PRECAUCIÓN';
      semDesc.innerText = 'El equipo opera bien, pero conviene vigilar desgaste de batería o temperatura.';
    } else {
      sem.className = 'banner banner-ok'; semTit.className = 'banner-title ok';
      semTit.innerText = '● TODO OK';
      semDesc.innerText = 'Sin anomalías críticas de hardware, carga, seguridad ni pruebas manuales fallidas.';
    }

    document.getElementById('valModelo').innerText = d.modelo;
    document.getElementById('valModeloHelp').innerText = 'Android ' + (d.version_android || '-') + ' | Parche ' + (d.parche_seguridad || '-') + ' | Compilación: ' + (d.compilacion || '-');

    var elBatOrig = document.getElementById('valBatOriginal');
    elBatOrig.innerText = batOrig; elBatOrig.className = (batOrig === 'No') ? 'card-val alert' : 'card-val ok';
    document.getElementById('valBSOH').innerText = bsohVal + '% (' + nivelSalud(bsohVal) + ')';
    document.getElementById('valASOC').innerText = (b.indicador_asoc || 'N/A') + '%';
    document.getElementById('valCiclos').innerText = ciclosVal + ' ciclos';
    document.getElementById('valPrimerUso').innerText = b.primer_uso || 'N/A';
    document.getElementById('valProteccion').innerText = b.modo_proteccion || 'N/A';
    document.getElementById('valSerie').innerText = b.serie_bateria || 'No registrada en este modelo';

    var elPin = document.getElementById('valDiagPin');
    elPin.innerText = sucPin; elPin.className = (sucPin === 'Sí') ? 'card-val alert' : 'card-val ok';
    document.getElementById('valPinHelp').innerText = u.diagnostico_pin || 'Sin anomalías.';
    document.getElementById('valVI').innerText = (u.voltaje_actual || '-') + ' | ' + (u.corriente_actual || '-');
    document.getElementById('valTemp').innerText = (u.temp_actual || '-') + '°C / Máx ' + (u.temp_maxima || '-') + '°C';
    document.getElementById('valMaxCurr').innerText = u.max_corriente_carga || 'N/A';
    document.getElementById('valProtocolo').innerText = u.protocolo_carga || 'NONE';
    document.getElementById('valErrUsb').innerText = (u.rebotes_usb || 0) + ' reb | ' + (u.eventos_dcerr || 0) + ' DCErr | ' + (u.eventos_undervoltage || 0) + ' UV';

    dibujarGraficaApp(d.grafica_carga || []);

    var elBb = document.getElementById('valBaseband');
    elBb.innerText = c.baseband || 'N/A';
    if (fallaModem) elBb.className = 'card-val alert';
    document.getElementById('valWifi').innerText = (c.wifi_rssi || '-') + ' | ' + (c.wifi_banda || '-');
    document.getElementById('valSim').innerText = (c.sim_estado || '-') + ' (' + (c.operadora || '-') + ')';
    document.getElementById('valRedBt').innerText = (c.red_movil || '-') + ' | BT: ' + (c.bt_estado || '-');

    var ramTot = parseFloat(p.ram_total_mb) || 0, ramLib = parseFloat(p.ram_libre_mb) || 0;
    var ramUsa = Math.max(0, ramTot - ramLib);
    dibujarTorta('pieRAM', ramUsa, ramTot, '#00d9ff', '#303438');
    document.getElementById('valRAM').innerHTML =
      '<b>Usada:</b> ' + ramUsa.toFixed(0) + ' MB<br><b>Libre:</b> ' + ramLib.toFixed(0) + ' MB<br><b>Total:</b> ' + ramTot.toFixed(0) + ' MB';

    var almTot = parseFloat(p.almacenamiento_total_gb) || 0, almLib = parseFloat(p.almacenamiento_libre_gb) || 0;
    var almUsa = Math.max(0, almTot - almLib);
    dibujarTorta('pieStorage', almUsa, almTot, '#ffd93d', '#303438');
    document.getElementById('valStorage').innerHTML =
      '<b>Usado:</b> ' + almUsa.toFixed(1) + ' GB<br><b>Libre:</b> ' + almLib.toFixed(1) + ' GB<br><b>Total:</b> ' + almTot.toFixed(1) + ' GB';

    var elRut = document.getElementById('valRuteado');
    elRut.innerText = ruteado; elRut.className = (ruteado === 'Sí') ? 'card-val alert' : 'card-val ok';
    document.getElementById('valBoot').innerText = (p.bootloader || '-') + ' | Knox ' + (p.knox_bit || '0x0');
    document.getElementById('valRes').innerText = p.resolucion_pantalla || '-';
    document.getElementById('valUptime').innerText = p.uptime || '-';
    document.getElementById('valModos').innerText = 'Avión: ' + (p.modo_avion || '-') + ' | GPS: ' + (p.ubicacion || '-') + ' | Ahorro: ' + (p.ahorro_energia || '-');
    document.getElementById('valSensores').innerText = p.sensores || '-';
  }).catch(e => console.log(e));
}

setInterval(actualizarDatosFisicos, intervalo);
setInterval(chequearApp, 2000);
document.addEventListener('visibilitychange', function() { if (!document.hidden) { actualizarDatosFisicos(); chequearApp(); } });
actualizarDatosFisicos();
chequearApp();
</script>
</body>
</html>
)HTML";

// ======================================================
// HANDLERS WEB
// ======================================================
void paginaPrincipal() {
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server.send_P(200, "text/html; charset=utf-8", paginaHTML);
}

void seleccionarPotenciaWeb() {
  if (server.hasArg("i")) {
    int indice = server.arg("i").toInt();
    if (indice >= 0 && indice < CANT_POTENCIAS) {
      opcionPotencia = indice;
      potenciaSeleccionadaW = POTENCIAS[opcionPotencia];
      potenciaConfirmada = true;
      potenciaInsuficiente = false;
      pantallaActual = PANTALLA_MEDICION;
      idPrueba++;
      estadisticasInicializadas = false;
      cantidadMuestras = 0;
      ultimaFirmaDiagnostico = -999;
      dibujarMedicion();
    }
  }
  server.send(200, "text/plain", "OK");
}

void enviarDatos() {
  String json = "{";
  json += "\"corriente\":" + String(corriente_mA, 3) + ",";
  json += "\"voltaje\":" + String(tension_V, 3) + ",";
  json += "\"potencia\":" + String(potencia_mW, 3) + ",";
  json += "\"corrienteMin\":" + String(corrienteMin, 3) + ",";
  json += "\"corrienteMax\":" + String(corrienteMax, 3) + ",";
  json += "\"tensionMin\":" + String(tensionMin, 3) + ",";
  json += "\"tensionMax\":" + String(tensionMax, 3) + ",";
  json += "\"potenciaMin\":" + String(potenciaMin, 3) + ",";
  json += "\"potenciaMax\":" + String(potenciaMax, 3) + ",";
  json += "\"opcionPotencia\":" + String(opcionPotencia) + ",";
  json += "\"potenciaSeleccionada\":" + String(potenciaSeleccionadaW) + ",";
  json += "\"idPrueba\":" + String(idPrueba) + ",";
  json += "\"falla\":" + String(fallaActual()) + ",";
  json += "\"inaDisponible\":" + String(inaDisponible ? "true" : "false");
  json += "}";

  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server.send(200, "application/json", json);
}

void handleGetUltimoDato() {
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  if (ultimoDiagnosticoJSON == "") {
    server.send(200, "application/json", "{\"hay_datos\":false}");
  } else {
    server.send(200, "application/json", ultimoDiagnosticoJSON);
  }
}

void handlePostTelemetria() {
  if (!server.hasArg("plain")) {
    server.send(400, "text/plain", "Cuerpo vacio");
    return;
  }
  ultimoDiagnosticoJSON = server.arg("plain");
  Serial.println("\n>>> REPORTE APP DIATEM RECIBIDO <<<");
  server.send(200, "application/json", "{\"status\":\"OK\"}");
}

void handleDescargarAPK() {
  if (LittleFS.exists("/DIATEM.apk")) {
    File apk = LittleFS.open("/DIATEM.apk", "r");
    server.sendHeader("Content-Type", "application/vnd.android.package-archive");
    server.sendHeader("Content-Disposition", "attachment; filename=\"DIATEM.apk\"");
    server.sendHeader("Connection", "close");
    server.streamFile(apk, "application/vnd.android.package-archive");
    apk.close();
  } else {
    server.send(404, "text/plain", "Sube DIATEM.apk desde http://192.168.4.1/admin");
  }
}

void handleAdmin() {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'><title>DIATEM Admin</title></head><body>";
  html += "<h3>Subir instalador DIATEM.apk</h3>";
  html += "<form method='POST' action='/upload' enctype='multipart/form-data'>";
  html += "<input type='file' name='data' accept='.apk' required><br><br>";
  html += "<button type='submit'>Guardar en memoria Flash</button>";
  html += "</form></body></html>";
  server.send(200, "text/html", html);
}

void handleFileUpload() {
  HTTPUpload& upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    archivoSubida = LittleFS.open("/DIATEM.apk", "w");
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (archivoSubida) archivoSubida.write(upload.buf, upload.currentSize);
  } else if (upload.status == UPLOAD_FILE_END) {
    if (archivoSubida) {
      archivoSubida.close();
      Serial.printf("[SUBIDA OK] %u bytes\n", upload.totalSize);
    }
  }
}

void redireccionPortal() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

// ======================================================
// SETUP
// ======================================================
void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);

  LittleFS.begin(true);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  bool apIniciado = WiFi.softAP(ssid);
  Serial.println(apIniciado ? "AP DIATEM iniciado" : "ERROR al iniciar AP DIATEM");

  dnsServer.start(53, "*", apIP);

  Wire.begin(INA_SDA, INA_SCL);
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.initR(INITR_144GREENTAB);
  tft.setRotation(0);

  inaDisponible = ina226.init();
  if (!inaDisponible) {
    Serial.println("ADVERTENCIA: INA226 no detectado en I2C 0x40; DIATEM sigue en modo sin medicion.");
  } else {
    Serial.println("INA226 detectado correctamente.");
    ina226.setAverage(INA226_AVERAGE_1);
    ina226.setConversionTime(INA226_CONV_TIME_140);
    ina226.setMeasureMode(INA226_CONTINUOUS);
    ina226.setResistorRange(SHUNT_OHMS, INA_MAX_CURRENT_A);
  }

  // Rutas unificadas
  server.on("/", HTTP_GET, paginaPrincipal);
  server.on("/datos", HTTP_GET, enviarDatos);
  server.on("/potencia", HTTP_GET, seleccionarPotenciaWeb);

  server.on("/api/datos", HTTP_GET, handleGetUltimoDato);
  server.on("/telemetria", HTTP_POST, handlePostTelemetria);
  server.on("/descargar-apk", HTTP_GET, handleDescargarAPK);
  server.on("/admin", HTTP_GET, handleAdmin);
  server.on("/upload", HTTP_POST, []() {
    server.send(200, "text/html", "<h3>APK guardada con exito</h3><p><a href='/'>Ir al portal</a></p>");
  }, handleFileUpload);

  // Portal cautivo (Android / Apple / Windows)
  server.on("/generate_204", paginaPrincipal);
  server.on("/gen_204", paginaPrincipal);
  server.on("/hotspot-detect.html", paginaPrincipal);
  server.on("/library/test/success.html", paginaPrincipal);
  server.on("/fwlink", paginaPrincipal);
  server.on("/connecttest.txt", paginaPrincipal);
  server.on("/redirect", paginaPrincipal);
  server.onNotFound(redireccionPortal);

  server.begin();

  mostrarUTN();
  mostrarDIATEM();

  pantallaActual = PANTALLA_SELECCION;
  dibujarMenuPotencia();

  Serial.print("DIATEM Unificado activo en IP: ");
  Serial.println(WiFi.softAPIP());
}

// ======================================================
// LOOP
// ======================================================
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  controlarInterfaz();
  ejecutarDiagnosticos();

  unsigned long ahora = millis();
  if (ahora - ultimaMedicion >= INTERVALO_MEDICION) {
    ultimaMedicion = ahora;

    if (inaDisponible) {
      shunt_mV = ina226.getShuntVoltage_mV();
      tension_V = ina226.getBusVoltage_V();
      corriente_mA = ina226.getCurrent_mA();
      potencia_mW = tension_V * corriente_mA;

      actualizarEstadisticas();
      evaluarPotenciaSeleccionada();
      agregarMuestraTFT(corriente_mA);
    } else {
      shunt_mV = tension_V = corriente_mA = potencia_mW = 0.0f;
    }

    if (pantallaActual == PANTALLA_MEDICION) {
      dibujarMedicion();
    } else if (pantallaActual == PANTALLA_DIAGNOSTICO) {
      dibujarDiagnostico(false);
    }
  }
}