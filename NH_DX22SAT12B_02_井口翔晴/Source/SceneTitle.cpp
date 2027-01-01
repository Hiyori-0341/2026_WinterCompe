#include "SceneTitle.h"
#include "SceneManager.h"
#include "SaveSystem.h"
#include "SuspendSystem.h"
#include "InputManager.h"
#include "Defines.h"
#include <algorithm>
#include <cmath>

SceneTitle::SceneTitle()
{
    RefreshCommands();
    if (!m_renderer.Init()) MessageBoxA(nullptr, "Title initialization failed.", "Error", MB_OK);
}
void SceneTitle::RefreshCommands()
{
    m_hasSave=SaveSystem::Exists(); m_hasSuspend=SuspendSystem::Exists();
    m_commands.clear();
    if(m_hasSave)m_commands.push_back(Command::Continue);
    if(m_hasSuspend)m_commands.push_back(Command::Resume);
    m_commands.push_back(Command::NewGame);m_commands.push_back(Command::Quit);
    m_selectedIndex=std::clamp(m_selectedIndex,0,static_cast<int>(m_commands.size())-1);
}
void SceneTitle::Execute(Command command)
{
    auto& manager=SceneManager::Instance();
    if(command==Command::Continue)manager.ContinueGame();
    else if(command==Command::Resume)manager.ResumeGame();
    else if(command==Command::NewGame)manager.NewGame();
    else PostQuitMessage(0);
    RefreshCommands();
}
void SceneTitle::Update()
{
    auto& input=InputManager::Instance();m_elapsed+=1.0f/fFPS;
    if(!m_renderer.IsReady())return;
    if(m_stage==Stage::Prompt)
    {
        bool pressed=false;
        for(int key=1;key<256;++key)pressed|=input.IsKeyTrigger(static_cast<BYTE>(key));
        auto& controller=input.GetController();
        for(unsigned int bit=1;bit<=0x8000;bit<<=1)pressed|=controller.IsButtonTrigger(static_cast<WORD>(bit));
        pressed|=controller.GetLeftTrigger()>0.5f||controller.GetRightTrigger()>0.5f;
        if(pressed)m_stage=Stage::Menu;
        return;
    }
    if(m_stage==Stage::Confirm)
    {
        if(input.IsTrigger(InputAction::Cancel)){m_stage=Stage::Menu;return;}
        if(input.IsTrigger(InputAction::Decide))
        {
            if(m_confirmYes)Execute(m_pending);
            m_stage=Stage::Menu;return;
        }
        if(input.IsRepeat(InputAction::Up)!=input.IsRepeat(InputAction::Down))m_confirmYes=!m_confirmYes;
        return;
    }
    if(input.IsTrigger(InputAction::Cancel)){m_stage=Stage::Prompt;return;}
    if(input.IsTrigger(InputAction::Decide))
    {
        const auto command=m_commands[m_selectedIndex];
        if((command==Command::NewGame&&(m_hasSave||m_hasSuspend))||(command==Command::Continue&&m_hasSuspend))
        {m_pending=command;m_confirmYes=false;m_stage=Stage::Confirm;}
        else Execute(command);
        return;
    }
    const bool up=input.IsRepeat(InputAction::Up),down=input.IsRepeat(InputAction::Down);
    if(up!=down)m_selectedIndex=(m_selectedIndex+(up?-1:1)+static_cast<int>(m_commands.size()))%static_cast<int>(m_commands.size());
}
void SceneTitle::Draw()
{
    if(!m_renderer.IsReady())return;
    m_renderer.BeginWindow();
    if(m_stage==Stage::Prompt)
    {
        if(std::sin(m_elapsed*3.0f)>-0.5f)m_renderer.DrawLabel("Press Any Button",{490,330},28);
    }
    else if(m_stage==Stage::Confirm)
    {
        m_renderer.DrawLabel(m_pending==Command::NewGame
            ?u8"地上・中断データを破棄して、はじめから遊びますか？"
            :u8"中断データを破棄して、地上のセーブから再開しますか？",{240,260},24);
        m_renderer.DrawLabel(u8"中断した探索には戻れなくなります。",{300,310},20);
        m_renderer.DrawLabel(u8"はい",{500,390},24);m_renderer.DrawLabel(u8"いいえ",{500,450},24);
        m_renderer.DrawCursor({460,m_confirmYes?394.0f:454.0f,16,16});
    }
    else
    {
        for(std::size_t i=0;i<m_commands.size();++i)
        {
            const char* text="";
            switch(m_commands[i])
            {
            case Command::Continue:text=u8"続きから";break;
            case Command::Resume:text=u8"中断したところからはじめる";break;
            case Command::NewGame:text=u8"はじめから";break;
            case Command::Quit:text=u8"ゲームをやめる";break;
            }
            const float y=250+65.0f*i;m_renderer.DrawLabel(text,{420,y},26);
            if(static_cast<int>(i)==m_selectedIndex)m_renderer.DrawCursor({380,y+4,16,16});
        }
        m_renderer.DrawLabel(u8"上下: 選択    Enter / A: 決定",{400,570},20);
    }
    m_renderer.EndWindow();
}
