# Sistema IoT simulado: monitoreo ambiental con ESP32

## Objetivo
Monitorear temperatura, humedad y luminosidad con un ESP32 simulado en Wokwi, enviar los datos a ThingSpeak por WiFi y controlar automáticamente un LED según la temperatura.

## Componentes
- ESP32 DevKit
- Sensor DHT22 (temperatura y humedad) en GPIO 4
- LDR / fotorresistor (luminosidad) en GPIO 34
- LED rojo + resistencia de 220 ohm (actuador) en GPIO 26

## Funcionamiento general
1. El ESP32 se conecta a la red WiFi simulada Wokwi-GUEST.
2. Cada 2 segundos lee los sensores y evalúa la condición del actuador.
3. Cada 30 segundos publica en ThingSpeak: temperatura, humedad, luz (%) y estado del LED.
4. Los tiempos se controlan con millis(); no se usa delay() en loop().

## Condición de activación del actuador
El LED se enciende cuando la temperatura es mayor a 28 °C y se apaga cuando es menor o igual. El umbral se cambia en la constante TEMP_LIMITE.

## Configuración de ThingSpeak
1. Crear una cuenta en thingspeak.com.
2. Crear un canal con 4 campos: Field 1 = Temperatura, Field 2 = Humedad, Field 3 = Luz (%), Field 4 = LED.
3. Copiar el Channel ID y la Write API Key en el código (CHANNEL_ID y WRITE_API_KEY).
4. Agregar gráficos (Field Chart) para los campos.

## Cómo ejecutar la simulación
1. Crear un proyecto ESP32 en Wokwi.
2. Cargar sketch.ino, diagram.json y libraries.txt de este repositorio.
3. Completar CHANNEL_ID y WRITE_API_KEY con los datos propios.
4. Iniciar la simulación y subir la temperatura del DHT22 por encima de 28 °C para ver el LED encenderse.
5. Revisar el Monitor Serial ("Enviado OK") y los gráficos en ThingSpeak.

## Seguridad
Las credenciales reales no se publican en este repositorio. El código usa valores de ejemplo.
