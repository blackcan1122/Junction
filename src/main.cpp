#include "Base/Core.h"
#include "Base/GameInstance.h"
#include "Base/GameMode.h"
#include <iostream>


class JunctionGameMode : public GameMode
{
public:
    virtual void Update() override
    {
		std::cout << "JunctionGameMode::Update()" << std::endl;
        GameMode::Update();

    }
    virtual void BeginPlay() override
    {
		std::cout << "JunctionGameMode::BeginPlay()" << std::endl;
    }



};

int main(int argc, char* argv[])
{
    std::cout << "Registering Menu game mode..." << std::endl;
    GameInstance::RegisterGameMode("Menu", []() { return new JunctionGameMode(); });

    GameInstance::SetStartupGameMode("Menu");
    std::cout << "Calling InitGameInstance..." << std::endl;

	int InitialScreenWidth = 1280;
	int InitialScreenHeight = 720;

    GameInstance::InitGameInstance(WindowProperties(InitialScreenWidth, InitialScreenHeight, 60, false, false));
    return 0;
}