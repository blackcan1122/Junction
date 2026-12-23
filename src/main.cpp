#include "Base/Core.h"
#include "Base/GameInstance.h"
#include "Base/GameMode.h"
#include <iostream>
#include "node.hpp"
#include "nodemanager.hpp"

#include "Rendering/GraphicSubSystem.hpp"
#include "Controls/ControlSubSystem.hpp"

class JunctionGameMode : public GameMode
{
public:
    JunctionGameMode()
    {
        SetName("JunctionGameMode");
	}
    virtual void Update() override
    {
		GetRuntimeContext().GetSubSystem<GraphicSubSystem>().ClearBackground(Sonar::BLACK);
        GameMode::Update();
    }
    virtual void BeginPlay() override
    {
        GraphicSubSystem& GSS = GetRuntimeContext().GetSubSystem<GraphicSubSystem>();
        ControlSubSystem& CSS = GetRuntimeContext().GetSubSystem<ControlSubSystem>();

        SoftObjectPath<NodeManager> NM = NewObject<NodeManager>(GSS, CSS);

        // Main Line A
        auto NodeA1 = NewObject<Node>("A1");
        auto NodeA2 = NewObject<Node>("A2");
        auto NodeA3 = NewObject<Node>("A3");
        auto NodeA4 = NewObject<Node>("A4");
        auto NodeA5 = NewObject<Node>("A5");
        auto NodeA6 = NewObject<Node>("A6");
        auto NodeA7 = NewObject<Node>("A7");
        auto NodeA8 = NewObject<Node>("A8");

        // Main Line B
        auto NodeB1 = NewObject<Node>("B1");
        auto NodeB2 = NewObject<Node>("B2");
        auto NodeB3 = NewObject<Node>("B3");
        auto NodeB4 = NewObject<Node>("B4");
        auto NodeB5 = NewObject<Node>("B5");
        auto NodeB6 = NewObject<Node>("B6");
        auto NodeB7 = NewObject<Node>("B7");
        auto NodeB8 = NewObject<Node>("B8");

        // Main Line C
        auto NodeC1 = NewObject<Node>("C1");
        auto NodeC2 = NewObject<Node>("C2");
        auto NodeC3 = NewObject<Node>("C3");
        auto NodeC4 = NewObject<Node>("C4");
        auto NodeC5 = NewObject<Node>("C5");
        auto NodeC6 = NewObject<Node>("C6");
        auto NodeC7 = NewObject<Node>("C7");
        auto NodeC8 = NewObject<Node>("C8");

        // Branch Line D
        auto NodeD1 = NewObject<Node>("D1");
        auto NodeD2 = NewObject<Node>("D2");
        auto NodeD3 = NewObject<Node>("D3");
        auto NodeD4 = NewObject<Node>("D4");
        auto NodeD5 = NewObject<Node>("D5");
        auto NodeD6 = NewObject<Node>("D6");

        // Main Line A
        Node::ConnectNodes(NodeA1, NodeA2);
        Node::ConnectNodes(NodeA2, NodeA3);
        Node::ConnectNodes(NodeA3, NodeA4);
        Node::ConnectNodes(NodeA4, NodeA5);
        Node::ConnectNodes(NodeA5, NodeA6);
        Node::ConnectNodes(NodeA6, NodeA7);
        Node::ConnectNodes(NodeA7, NodeA8);

        // Main Line B
        Node::ConnectNodes(NodeB1, NodeB2);
        Node::ConnectNodes(NodeB2, NodeB3);
        Node::ConnectNodes(NodeB3, NodeB4);
        Node::ConnectNodes(NodeB4, NodeB5);
        Node::ConnectNodes(NodeB5, NodeB6);
        Node::ConnectNodes(NodeB6, NodeB7);
        Node::ConnectNodes(NodeB7, NodeB8);

        // Main Line C
        Node::ConnectNodes(NodeC1, NodeC2);
        Node::ConnectNodes(NodeC2, NodeC3);
        Node::ConnectNodes(NodeC3, NodeC4);
        Node::ConnectNodes(NodeC4, NodeC5);
        Node::ConnectNodes(NodeC5, NodeC6);
        Node::ConnectNodes(NodeC6, NodeC7);
        Node::ConnectNodes(NodeC7, NodeC8);

        // Interconnections A - B
        Node::ConnectNodes(NodeA2, NodeB2);
        Node::ConnectNodes(NodeA4, NodeB4);
        Node::ConnectNodes(NodeA6, NodeB6);
        Node::ConnectNodes(NodeA8, NodeB8);

        // Interconnections B - C
        Node::ConnectNodes(NodeB2, NodeC2);
        Node::ConnectNodes(NodeB4, NodeC4);
        Node::ConnectNodes(NodeB5, NodeC5);
        Node::ConnectNodes(NodeB8, NodeC8);

        // Central Junction
        Node::ConnectNodes(NodeB4, NodeA3);
        Node::ConnectNodes(NodeB4, NodeC3);

        // Branch Line D
        Node::ConnectNodes(NodeC4, NodeD1);
        Node::ConnectNodes(NodeD1, NodeD2);
        Node::ConnectNodes(NodeD2, NodeD3);
        Node::ConnectNodes(NodeD3, NodeC6);

        // Terminal branches
        Node::ConnectNodes(NodeD2, NodeD5);
        Node::ConnectNodes(NodeD5, NodeD4);
        Node::ConnectNodes(NodeD5, NodeD6);

        // Register Nodes
        if (auto NMPtr = NM.TryLoad())
        {
            NMPtr->AddNode(NodeA1);
            NMPtr->AddNode(NodeA2);
            NMPtr->AddNode(NodeA3);
            NMPtr->AddNode(NodeA4);
            NMPtr->AddNode(NodeA5);
            NMPtr->AddNode(NodeA6);
            NMPtr->AddNode(NodeA7);
            NMPtr->AddNode(NodeA8);

            NMPtr->AddNode(NodeB1);
            NMPtr->AddNode(NodeB2);
            NMPtr->AddNode(NodeB3);
            NMPtr->AddNode(NodeB4);
            NMPtr->AddNode(NodeB5);
            NMPtr->AddNode(NodeB6);
            NMPtr->AddNode(NodeB7);
            NMPtr->AddNode(NodeB8);

            NMPtr->AddNode(NodeC1);
            NMPtr->AddNode(NodeC2);
            NMPtr->AddNode(NodeC3);
            NMPtr->AddNode(NodeC4);
            NMPtr->AddNode(NodeC5);
            NMPtr->AddNode(NodeC6);
            NMPtr->AddNode(NodeC7);
            NMPtr->AddNode(NodeC8);

            NMPtr->AddNode(NodeD1);
            NMPtr->AddNode(NodeD2);
            NMPtr->AddNode(NodeD3);
            NMPtr->AddNode(NodeD4);
            NMPtr->AddNode(NodeD5);
            NMPtr->AddNode(NodeD6);
        }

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