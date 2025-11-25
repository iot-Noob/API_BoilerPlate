#include "../include/App.h"
 

App::App()
	: app(std::make_unique<CrowApp>())
{
	std::cout<<"App initialized with CrowApp instance.\n";
}

App::~App(){
    std::cout<<"App destructor called, cleaning up.\n";
}

CrowApp& App::get_app()
{
	return *app;
}

void App::register_routes()
{
}

