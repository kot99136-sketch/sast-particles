#include "particle.h"
#include "simulation.h"
#include <iostream>

// Объявляем нашу уязвимую функцию, которая находится в particle.cpp
extern void vulnerableFunction(const char* input);

int main() {
    std::vector<Particle*> particles;
    
    ClassicalParticle cp(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f);
    QuantumParticle qp(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, "electron");
    
    particles.push_back(&cp);
    particles.push_back(&qp);
    
    printSimulationSummary(particles);
    
    // --- ВНЕДРЕНИЕ УЯЗВИМОСТИ ДЛЯ SAST ---
    std::cout << "\n--- Testing Security Gate ---" << std::endl;
    
    // Вызываем функцию с заведомо длинной строкой. 
    // Строка длиннее 10 символов вызовет переполнение буфера (CWE-120).
    vulnerableFunction("This_string_is_way_too_long_for_a_10_byte_buffer");
    
    return 0;
}
