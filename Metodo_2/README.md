Permite subir un .bin a una pagina servida por el ESP32

Flujo de trabajo:

Primera vez (por USB):

Subir el código con ota_web.h incluido

El ESP32 tiene el servidor web OTA

Actualizaciones siguientes (por web):

Modificar el código de acuerdo al proyecto (agregar funciones, cambiar lógica, etc.)

Obligatorias las sentencias:  #include "ota_web.h" y las llamadas setupOTA() / handleOTA()

Compilar el .bin (En IDE de arduino sketch->export compiled binary y queda en la carpeta del programa)

Subir por web

El nuevo firmware también tiene el servidor web OTA
