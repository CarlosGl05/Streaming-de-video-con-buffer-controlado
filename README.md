# 🎥 Simulación de Streaming de Video con Buffer Controlado (Sliding Window)

Este proyecto implementa una **simulación de streaming de video** en **C++** utilizando un **buffer gestionado mediante una ventana deslizante (Sliding Window)**. El objetivo es modelar la recepción y reproducción de datos bajo condiciones de red inestables, permitiendo comprender conceptos clave de concurrencia, buffers circulares y sistemas de streaming en tiempo real.

---

## 📂 Estructura del Repositorio

```
├── main.cpp         # Código fuente principal (toda la lógica)
├── video.txt        # Archivo de entrada: contiene los "chunks" de video (¡obligatorio!)
├── README.md        # Este archivo
└── .vscode/         # Configuración para desarrollo en VS Code
    ├── tasks.json
    ├── launch.json
    └── c_cpp_properties.json
```

> ⚠️ **Importante:** El archivo `video.txt` **debe estar presente** en la misma carpeta que `main.cpp` para que la simulación funcione correctamente.

---

## ▶️ Cómo Compilar y Ejecutar

1. **Prepara el archivo `video.txt`**
   - Crea un archivo de texto con al menos 10–20 líneas (cada línea representa un chunk de video).

2. **Compila el proyecto** (desde la raíz del repositorio):

   ```bash
   g++ -std=c++17 main.cpp -o streaming_sim -pthread
   ```

3. **Ejecuta la simulación**:

   ```bash
   ./streaming_sim
   ```

---

## 🖥️ Ejemplo de Salida

```
===== Simulación de Streaming con Sliding Window =====
Buffer máximo: 5 chunks
------------------------------------------------------
📦 Chunk recibido: Frame_001
📦 Chunk recibido: Frame_002
🎬 Reproduciendo: Frame_001
>> Conexión caída ❌
🌐 Sin conexión: la llegada de datos se detiene...
⏳ Buffering... [2/5]
>> Conexión recuperada ✅
📦 Chunk recibido: Frame_003
▶️  Buffer lleno -> reanudando reproducción.
...
===== Simulación Finalizada =====
```

---

## ⚙️ Parámetros Configurables

Los siguientes valores pueden ajustarse directamente en `main.cpp`:

| Parámetro                | Valor por defecto | Descripción                                      |
|--------------------------|------------------|--------------------------------------------------|
| `BUFFER_SIZE`            | 5                | Capacidad máxima del buffer (en chunks)          |
| Frecuencia de chunks     | 150 ms           | Intervalo entre recepción de chunks              |
| FPS de reproducción      | ~4 FPS (250 ms)  | Intervalo entre frames reproducidos              |
| Probabilidad de caída    | 15%              | Cada 500 ms hay 15% de perder conexión           |
| Duración offline         | 3–5 segundos     | Tiempo aleatorio sin conexión                    |

---

## 💡 Características Clave

- **Buffer circular seguro para hilos:** Utiliza `std::deque` y `std::mutex` para evitar condiciones de carrera.
- **Tres hilos concurrentes:**
  - 🌐 `network_simulator`: simula caídas de red.
  - 📥 `data_stream`: lee `video.txt` y alimenta el buffer.
  - 🎬 `player`: reproduce frames o entra en modo buffering según el estado del buffer.
- **Manejo robusto de buffering:** Espera a que el buffer se llene (o termine el stream) antes de reproducir.
- **Finalización limpia:** Todos los hilos se sincronizan antes de terminar.

---

## 👥 Autores

- Angeles Araiza García
- Angel Landin Lopez
- Monica Isabel Torres Garcia
- Carlos Andrés Gloria Cortes

**Actividad:** Streaming de video con buffer controlado  
**Fecha de entrega:** Lunes, 6 de octubre, 23:59  
**Curso:** Programación de estructuras de datos y algoritmos fundamentales

---