#!/usr/bin/env python3
"""
Packet Generator for Cortex-M Communication Testing
"""

import serial
import struct
import time
import argparse
from enum import IntEnum

class Command(IntEnum):
    LED_CONTROL = 0x01
    SENSOR_REQUEST = 0x02
    CONFIG_UPDATE = 0x03
    SYSTEM_STATUS = 0x04
    ERROR_RESPONSE = 0x05
    ACKNOWLEDGE = 0x06
    DATA_STREAM = 0x07
    HEARTBEAT = 0x08

class PacketGenerator:
    def __init__(self, port, baudrate=115200):
        self.ser = serial.Serial(port, baudrate, timeout=1)
        self.packet_count = 0
        
    def calculate_checksum(self, data):
        checksum = 0
        for byte in data:
            checksum ^= byte
        return checksum
    
    def create_packet(self, command, data_bytes):
        """Create a protocol packet"""
        header = bytes([0xAA, 0x55])
        length = len(data_bytes)
        packet = header + bytes([command, length]) + data_bytes
        checksum = self.calculate_checksum(packet[2:])  # Exclude header
        return packet + bytes([checksum])
    
    def send_led_control(self, led_id, action, brightness=50, duration=100):
        """Send LED control command"""
        data = struct.pack('BBBB', led_id, action, brightness, duration)
        packet = self.create_packet(Command.LED_CONTROL, data)
        self.send_packet(packet)
        print(f"Sent LED Control: ID={led_id}, Action={action}")
    
    def send_sensor_request(self, sensor_id, sampling_rate, sample_count):
        """Send sensor data request"""
        data = struct.pack('BBH', sensor_id, sampling_rate, sample_count)
        packet = self.create_packet(Command.SENSOR_REQUEST, data)
        self.send_packet(packet)
        print(f"Sent Sensor Request: ID={sensor_id}, Rate={sampling_rate}Hz")
    
    def send_heartbeat(self, uptime):
        """Send heartbeat packet"""
        data = struct.pack('I', uptime)
        packet = self.create_packet(Command.HEARTBEAT, data)
        self.send_packet(packet)
        print(f"Sent Heartbeat: Uptime={uptime}ms")
    
    def send_packet(self, packet):
        """Send raw packet"""
        self.ser.write(packet)
        self.packet_count += 1
        print(f"Packet {self.packet_count}: {packet.hex()}")
        time.sleep(0.1)  # Small delay
    
    def receive_packet(self, timeout=1):
        """Receive a packet"""
        start_time = time.time()
        buffer = b''
        
        while time.time() - start_time < timeout:
            if self.ser.in_waiting:
                byte = self.ser.read(1)
                buffer += byte
                
                # Check for complete packet
                if len(buffer) >= 4:  # Minimum packet size
                    if buffer[0] == 0xAA and buffer[1] == 0x55:
                        length = buffer[3]
                        expected_size = 4 + length + 1  # Header(2)+CMD+Len+Data+Checksum
                        
                        if len(buffer) >= expected_size:
                            # Verify checksum
                            received_checksum = buffer[-1]
                            calculated = self.calculate_checksum(buffer[2:-1])
                            
                            if received_checksum == calculated:
                                return buffer[:expected_size]
                            else:
                                print("Checksum error!")
                                buffer = b''  # Reset
        
        return None
    
    def monitor(self):
        """Monitor incoming packets"""
        print("Monitoring for incoming packets...")
        print("Press Ctrl+C to stop")
        
        try:
            while True:
                packet = self.receive_packet(0.5)
                if packet:
                    self.process_packet(packet)
        except KeyboardInterrupt:
            print("\nMonitoring stopped")
    
    def process_packet(self, packet):
        """Process received packet"""
        command = packet[2]
        length = packet[3]
        data = packet[4:4+length]
        
        print(f"\nReceived Packet:")
        print(f"  Command: {Command(command).name} (0x{command:02X})")
        print(f"  Length: {length}")
        print(f"  Data: {data.hex()}")
        
        if command == Command.SYSTEM_STATUS:
            if length >= 5:
                status, battery, uptime, temp = struct.unpack('BBHB', data[:5])
                print(f"  System Status: {status}")
                print(f"  Battery: {battery}%")
                print(f"  Uptime: {uptime}s")
                print(f"  Temperature: {temp}°C")
    
    def close(self):
        self.ser.close()

def main():
    parser = argparse.ArgumentParser(description='Packet Generator for Cortex-M Communication')
    parser.add_argument('port', help='Serial port (e.g., COM3 or /dev/ttyUSB0)')
    parser.add_argument('--baud', type=int, default=115200, help='Baud rate')
    parser.add_argument('--led', action='store_true', help='Send LED control')
    parser.add_argument('--sensor', action='store_true', help='Send sensor request')
    parser.add_argument('--heartbeat', action='store_true', help='Send heartbeat')
    parser.add_argument('--monitor', action='store_true', help='Monitor incoming packets')
    
    args = parser.parse_args()
    
    pg = PacketGenerator(args.port, args.baud)
    
    try:
        if args.monitor:
            pg.monitor()
        else:
            if args.led:
                pg.send_led_control(1, 1, 75, 200)  # LED ON
                time.sleep(1)
                pg.send_led_control(1, 0, 0, 0)     # LED OFF
            
            if args.sensor:
                pg.send_sensor_request(1, 10, 5)
            
            if args.heartbeat:
                pg.send_heartbeat(12345)
            
            # If no specific command, send a test sequence
            if not (args.led or args.sensor or args.heartbeat):
                print("Sending test sequence...")
                pg.send_led_control(1, 2, 50, 100)  # Toggle
                time.sleep(1)
                pg.send_sensor_request(1, 5, 10)
                time.sleep(1)
                pg.send_heartbeat(1000)
                
                # Monitor for responses
                for _ in range(5):
                    packet = pg.receive_packet(1)
                    if packet:
                        pg.process_packet(packet)
    
    finally:
        pg.close()

if __name__ == '__main__':
    main()
