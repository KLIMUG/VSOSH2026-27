import serial

PORT = "COM12"
BAUDRATE = 921600



def send(command):
    with serial.Serial(PORT, BAUDRATE) as rp:
        rp.reset_input_buffer()
        rp.write(command.encode("utf-8"))
        line = rp.readline()
        return line.decode("utf-8").split()


def move_x_y(x: int, y: int):
    move_a = x + y
    mode_b = x - y


def main():
    width, height = send("init")

    x, y = 100, 100
    # получение координат фишки

    send("move " + x, y)
