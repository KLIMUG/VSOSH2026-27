import serial

PORT = "COM12"
BAUDRATE = 921600

with serial.Serial(PORT, BAUDRATE) as rp:
    rp.reset_input_buffer()
    while True:
        command = input()
        rp.write(command.encode("utf-8"))
