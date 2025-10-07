#include <iostream>
#include <thread>
#include <chrono>
#include <deque>
#include <mutex>
#include <random>
#include <string>
#include <fstream>

using namespace std;

// -------------------- VARIABLES GLOBALES --------------------
deque<string> buffer;
const int BUFFER_SIZE = 5;
mutex mtx;
bool network_online = true;
bool stream_finished = false;

// -------------------- SIMULADOR DE RED (Sin cambios) --------------------
void network_simulator() {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> prob(0.0, 1.0); 

    while (!stream_finished) {
        if (prob(gen) < 0.15 && network_online) {
            network_online = false;
            cout << ">> Conexion caida ❌" << endl;
            this_thread::sleep_for(chrono::seconds(uniform_int_distribution<>(3, 5)(gen)));
            network_online = true;
            cout << ">> Conexion recuperada ✅" << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(500));
    }
    cout << ">> Simulador de red finalizado." << endl;
}

// -------------------- GENERADOR DE CHUNKS (Sin cambios) --------------------
void data_stream() {
    ifstream video_file("video.txt");
    string chunk_data;

    if (!video_file.is_open()) {
        cerr << "Error: No se pudo abrir el archivo video.txt" << endl;
        stream_finished = true;
        return;
    }

    while (getline(video_file, chunk_data)) {
        while (!network_online && !stream_finished) {
            cout << "🌐 Sin conexion: la llegada de datos se detiene..." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
        if(stream_finished) break;

        {
            lock_guard<mutex> lock(mtx);
            if (buffer.size() == BUFFER_SIZE) {
                buffer.pop_front();
            }
            buffer.push_back(chunk_data);
            cout << "📦 Chunk recibido: " << chunk_data << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(150));
    }
    
    if (!stream_finished) {
        cout << ">> Fin del stream (archivo leido por completo)." << endl;
        stream_finished = true;
    }
}

// -------------------- REPRODUCTOR DE VIDEO (CON CORRECCION DEL BUG) --------------------
void player() {
    bool is_buffering = true;

    while (!stream_finished || !buffer.empty()) {
        if (is_buffering) {
            size_t current_buffer_size;
            bool is_stream_done;
            {
                lock_guard<mutex> lock(mtx);
                current_buffer_size = buffer.size();
                is_stream_done = stream_finished; // Revisa el estado del stream de forma segura
            }

            cout << "⏳ Buffering... [" << current_buffer_size << "/" << BUFFER_SIZE << "]" << endl;

            // --- AQUI ESTA LA CORRECCION DEL BUG ---
            // Salimos del buffering si:
            // 1. El buffer se llena POR COMPLETO.
            // O 2. El stream ya TERMINO y queda ALGO por reproducir.
            if (current_buffer_size == BUFFER_SIZE || (is_stream_done && current_buffer_size > 0)) {
                is_buffering = false;
                if(is_stream_done){
                    cout << "▶️  Stream finalizado, reproduciendo ultimos chunks..." << endl;
                } else {
                    cout << "▶️  Buffer lleno -> reanudando reproduccion." << endl;
                }
            }
            // Si el stream termina y el buffer esta vacio, el bucle principal se encargara de terminar.
            
        } else { // Si no estamos en buffering, reproducimos
            string frame;
            {
                lock_guard<mutex> lock(mtx);
                if (!buffer.empty()) {
                    frame = buffer.front();
                    buffer.pop_front();
                }
            }

            if (!frame.empty()) {
                cout << "🎬 Reproduciendo: " << frame << endl;
            } else if (!stream_finished) {
                cout << ">> El buffer se vacio, re-buffering..." << endl;
                is_buffering = true;
            }
        }
        
        this_thread::sleep_for(chrono::milliseconds(250));
    }
    cout << ">> Reproductor finalizado." << endl;
}


// -------------------- FUNCION PRINCIPAL (Sin cambios) --------------------
int main() {
    cout << "===== Simulacion de Streaming con Sliding Window =====" << endl;
    cout << "Buffer maximo: " << BUFFER_SIZE << " chunks" << endl;
    cout << "------------------------------------------------------" << endl;

    thread t1(network_simulator);
    thread t2(data_stream);
    thread t3(player);

    t1.join();
    t2.join();
    t3.join();

    cout << "------------------------------------------------------" << endl;
    cout << "===== Simulacion Finalizada =====" << endl;

    return 0;
}