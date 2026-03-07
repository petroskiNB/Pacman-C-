#include "core/Application.hpp"
#include "core/IState.hpp"

#include "states/SelectState.hpp"
#include "states/ExitState.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <exception>

Application::Application(){
    m_ptr_state_current =std::make_unique<SelectState>(
            *this,
            sf::VideoMode({ 800,600 }),
            "Select Level"
        );
}

void Application::set_next_state(std::unique_ptr<IState> state){
    m_ptr_state_next = std::move(state);
}

void Application::apply_deferred_state_change(){
    if (m_ptr_state_next){
        m_ptr_state_current = std::move(m_ptr_state_next);
    }
}

int Application::run(){
    try{
        while (m_ptr_state_current && m_ptr_state_current->do_step()){
            apply_deferred_state_change();
        }
    }
    catch (const std::exception& ex){
        std::cout << ex.what() << '\n';
        return 1;
    }
    catch (...){
        std::cout << "Unknown exception\n";
        return 2;
    }
    return 0;
}
