import serial
import time
from pynput import mouse, keyboard
import threading

# CONFIGURAÇÃO
PORTA_SERIAL = 'COM3'   # Verifique se é a mesma do Arduino IDE
BAUD_RATE = 115200      # Tem que ser igual ao Serial.begin do Arduino

# Configuração de envio
INTERVALO_ENVIO = 0.1   # Envia no máximo 10 comandos por segundo
ultimo_envio = 0

# Tenta conectar ao ESP
try:
    print(f"Tentando conectar na porta {PORTA_SERIAL}...")
    arduino = serial.Serial(PORTA_SERIAL, BAUD_RATE, timeout=0.1)
    time.sleep(2) 
    print(f"✅ CONECTADO! O Robozinho deve estar piscando.")
except serial.SerialException:
    print(f"❌ ERRO: Não foi possível abrir a porta {PORTA_SERIAL}.")
    print("Dicas:\n1. O Monitor Serial do Arduino IDE está aberto? FECHE-O.\n2. A porta COM está certa?")
    exit()

# Função para enviar dados ao Arduino
def enviar_comando(comando):
    global ultimo_envio
    agora = time.time()
    
    # Só envia se já passou o tempo do intervalo 
    if agora - ultimo_envio > INTERVALO_ENVIO:
        try:
            arduino.write(comando.encode())
            ultimo_envio = agora
            # Descomente a linha abaixo se quiser ver os envios no terminal
            # print(f"Enviando: {comando}") 
        except Exception as e:
            print(f"Erro ao enviar: {e}")


# FUNÇÕES QUE OUVEM O MOUSE E TECLADO

# Quando o MOUSE se mexe -> Envia 'M' (Rosto: Olhando pro lado)
def on_move(x, y):
    enviar_comando('M')

def on_click(x, y, button, pressed):
    if pressed:
        enviar_comando('M')

def on_scroll(x, y, dx, dy):
    enviar_comando('M')

# Quando o TECLADO é usado -> Envia 'D' (Rosto: Feliz/Digitando)
def on_press(key):
    enviar_comando('D')

# INÍCIO DO PROGRAMA
print("\n--- MONITOR ATIVO ---")
print("Mexa o mouse -> Robô olha pro lado")
print("Digite algo -> Robô sorri")
print("Pare tudo -> Robô pisca (Ocioso)")
print("Pressione Ctrl+C no terminal para sair.\n")

# Inicia o ouvinte do Teclado (em background)
k_listener = keyboard.Listener(on_press=on_press)
k_listener.start()

# Inicia o ouvinte do Mouse (esse segura o programa rodando)
try:
    with mouse.Listener(on_move=on_move, on_click=on_click, on_scroll=on_scroll) as m_listener:
        m_listener.join()
except KeyboardInterrupt:
    print("\nEncerrando conexão...")
    arduino.close()
    print("Fim.")