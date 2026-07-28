#include <Wire.h>
#include <LiquidCrystal_I2C.h> //tem que baixar a biblioteca [ LiquidCrystal I2C ] by Frank de Brabander
#include <Keypad.h> //baixar a biblioteca [ Keypad ] by Mark Stanley, Alexander Brevig

// Endereço padrão do LCD no Tinkercad costuma ser 0x20 ou 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Configuração dos LEDs
const int ledVerde = 11;
const int ledVermelho = 12;

// Configuração do Teclado 4x4
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Variáveis para guardar a resposta do usuário
String resposta = "";
const int respostaCorreta = 20; // 4 vezes 5 = 20

void setup() {
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  
  // Inicia com LEDs apagados
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledVermelho, LOW);
  
  lcd.init();
  lcd.backlight();
  mostrarPergunta();
}

void loop() {
  char tecla = keypad.getKey();
  
  if (tecla) {
    // Se a tecla for um número, adicionamos à resposta
    if (tecla >= '0' && tecla <= '9') {
      resposta += tecla;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("4 X 5 = ?");
      lcd.setCursor(0,1);
      lcd.print(resposta);
    }
    
    // A tecla '*' limpa o que foi digitado se o usuário errar
    if (tecla == '*') {
      resposta = "";
      mostrarPergunta();
    }
    
    // A tecla '#' confirma a resposta final
    if (tecla == '#') {
      int valor = resposta.toInt(); // Transforma o texto digitado em número
      
      lcd.clear();
      if (valor == respostaCorreta) {
        digitalWrite(ledVerde, HIGH);
        digitalWrite(ledVermelho, LOW);
        lcd.setCursor(0,0);
        lcd.print("CORRETO!");
      } else {
        digitalWrite(ledVerde, LOW);
        digitalWrite(ledVermelho, HIGH);
        lcd.setCursor(0,0);
        lcd.print("ERRADO!");
      }
      
      // Espera 3 segundos para o usuário ver o resultado
      delay(3000); 
      
      // Apaga tudo e recomeça
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledVermelho, LOW);
      resposta = "";
      mostrarPergunta();
    }
  }
}

// Função para organizar a tela inicial
void mostrarPergunta() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Robo Entregador");
  lcd.setCursor(0,1);
  lcd.print("4 X 5 = ?");
}
