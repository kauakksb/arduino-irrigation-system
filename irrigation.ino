#include <Servo.h>

#include <LiquidCrystal_I2C.h>

#include <Wire.h>

// Varíaveis para display
#define COL 16 // Colunas
#define LIN 2 // Linhas
#define ENDE 0x27 // Endereço I2C

// Portas Arduino
const int botao_geral = 13;
const int botao_mudar = 12;
const int botao_selecionar = 11;
const int buzzer = 3;
const int servo1 = 2;

// Ângulo inicial
int angulo = 0;

// COnfigurando display (Endereço[I2C], Colunas, Linhas)
LiquidCrystal_I2C lcd (ENDE, COL, LIN);

// Instanciando Motor
Servo servo_motor;

// Função para colocar motor na posição inicial (0 graus)
void mover_motor_posicao_inicial(Servo servo)
{
  int posicao_atual;
  for(posicao_atual = servo.read(); posicao_atual > 0; posicao_atual--)
  {
    servo.write(posicao_atual);
    delay(5);
  }
}

// Move o motor um ângulo específico determinado pelos parâmetro (0 - 180)
void mover_motor_graus(Servo servo, int graus, int sentido,unsigned int intervalo)
{
  // Lê a posição inicial e cria uma variável de como parâmetro
  int angulo_final, angulo_atual = servo.read();
  int copia_angulo_atual = angulo_atual;

  // Move a distância prederteminada de acordo com o sentido definido
  if(sentido == 1)
  {
    // Calcula o ângulo final e move o motor incrementando sua posição
    angulo_final = angulo_atual + graus;
    for(int angulo_atual = servo.read(); angulo_atual <= angulo_final; angulo_atual++)
    {
      servo.write(angulo_atual);
      delay(intervalo);
    }
  }
  else
  {
    // Calcula o ângulo final e move o motor decrementando sua posição
    angulo_final = angulo_atual - graus;
    for(int angulo_atual = servo.read(); angulo_atual >= angulo_final; angulo_atual--)
    {
      servo.write(angulo_atual);
      delay(intervalo);
    }
  }
  // Delay após execução para evitar erros decorrentes de toques 
  delay(100);
  
}

// Realiza diferentes operações para irrigar um setor
void irrigar_setor(int num_setor)
{
  // Configurando display e outras variáveis de controle para irrigação
  int progresso = 0;
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Iniciando");
  lcd.setCursor(2, 1);
  lcd.print("Irrigacao");
  delay(2000);
  lcd.clear();
  lcd.home();
  lcd.print("Progresso: 0%");

  // Realiza a "irrigação" movimentando os motores
  for(int i = 0; i < 10; i++)
  {
    // Movimenta os motores invertendo o sentido de rotação até que a "irrigação" seja concluída
    mover_motor_graus(servo_motor, 180, 1, 5);
    mover_motor_graus(servo_motor, 180, -1, 5);
    lcd.clear();
    lcd.print("Progresso:");
    lcd.setCursor(11, 0);
    progresso = (i + 1) * 10;
    lcd.print(progresso);

    // Configura exibição do display de acordo com o display
    if (progresso != 100) lcd.setCursor(13, 0);

    else lcd.setCursor(14, 0);
    
    // Exibe ícone de porcentagem
    lcd.print("%");
  }
}

// Configurações de inicialização
void setup() {
  // Configurando portas do Arduino
  pinMode(botao_geral, INPUT_PULLUP);
  pinMode(botao_mudar, INPUT_PULLUP);
  pinMode(botao_selecionar, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  servo_motor.attach(servo1);
  
  // Iniciando comunicação com o display
  lcd.init();
  // Limpando a tela do display
  lcd.clear();
  Serial.begin(9600);

  // Movendo motor para o ângulo inicial
  mover_motor_posicao_inicial(servo_motor);
}

/* 
  Configura uma máquina de estados, na qual o usuário por meio de botões pode realizar 
  diferentes operações relativas ao controle dos setores. Sendo possível escolher qual 
  setor deseja "irrigar", sendo possível desligar, ligar e irrigar
 */
void loop() {

  int estado = 0;
  int estado_selecionado = 1;

  int leitura = digitalRead(botao_geral);
  int leitura_botao_mudanca, leitura_botao_selecionar;

  // Liga/ inicializa o aparelho uma vez que o botão liga/desliga é pressionado
  if(leitura == LOW)
  {
    // Altera variável de controle do estado
    estado = (estado + 1) & 1;

    // Ligando a luz do display
    digitalWrite(buzzer, HIGH);
    delay(80);
    digitalWrite(buzzer, LOW);
    lcd.backlight();
    delay(1000);
    lcd.clear();

    // Exibições de inicialização
    lcd.setCursor(1,0);
    lcd.print("Inicializando");
    delay(2000);
    lcd.clear();
    lcd.setCursor(2,0);
    lcd.print("Abrindo Menu");
    delay(2000);
    lcd.clear();
    lcd.setCursor(4, 0);
    lcd.print("Setor 1");
  }

  // Loop que opera enquanto o aparelho está ligado
  while(estado)
  {
    // Lê os botões relacionados a cada operação e executada cada conjunto de ações de acordo com o botão pressionado.
    leitura = digitalRead(botao_geral);
    leitura_botao_mudanca =  digitalRead(botao_mudar);
    leitura_botao_selecionar = digitalRead(botao_selecionar);
    // Botão de liga/desliga. Note que, nesse ponto, como o aparelho está ligado, a única operação que ele realiza é DESLIGAR
    if(leitura == LOW)
    {
      // Operações de desligamento
      estado = (estado + 1) & 1;
      digitalWrite(buzzer, HIGH);
      delay(80);
      digitalWrite(buzzer, LOW);
      lcd.clear();
      lcd.setCursor(3, 0);
      lcd.print("Desligando");
      delay(2000);
      lcd.clear();
      lcd.noBacklight();
    }
    // Altera conteúdo exibido pelo display, alterando o setor que se deseja irrigar seguindo uma sequência específica
    else if(leitura_botao_mudanca == LOW)
    {
      // Altera para o setor 2
      if(estado_selecionado == 1)
      {
        digitalWrite(buzzer, HIGH);
        delay(80);
        digitalWrite(buzzer, LOW);
        lcd.clear();
        lcd.setCursor(4, 0);
        lcd.print("Setor 2");
        delay(50);
        estado_selecionado = 2;
        
      }
      // Altera para setor 1 e 2 em conjunto
      else if(estado_selecionado == 2)
      {
        digitalWrite(buzzer, HIGH);
        delay(80);
        digitalWrite(buzzer, LOW);
        lcd.clear();
        lcd.setCursor(2, 0);
        lcd.print("Setor 1 e 2");
        delay(50);
        estado_selecionado = 3;
        
      }
      // Altera para setor 1
      else if(estado_selecionado == 3)
      {
        digitalWrite(buzzer, HIGH);
        delay(80);
        digitalWrite(buzzer, LOW);
        lcd.clear();
        lcd.setCursor(4, 0);
        lcd.print("Setor 1");
        delay(50);
        estado_selecionado = 1;
        
      }
    }
    // Inicia irrigação se o botão Irrigar for pressionado
    else if(leitura_botao_selecionar == LOW)
    {
      // Irriga o setor selecionado de acordo com a seleção feita no estado anterior
      if(estado_selecionado == 1)
      {
        irrigar_setor(1);
      }
    }
  }
}