void ApplyImGuiTheme()
{
    auto& colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_WindowBg] = ImVec4{ 0.1f, 0.1f, 0.13f, 1.0f };
    colors[ImGuiCol_MenuBarBg] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };

    // Border
    colors[ImGuiCol_Border] = ImVec4{ 0.44f, 0.37f, 0.61f, 0.29f };
    colors[ImGuiCol_BorderShadow] = ImVec4{ 0.0f, 0.0f, 0.0f, 0.24f };

    // Text
    colors[ImGuiCol_Text] = ImVec4{ 1.0f, 1.0f, 1.0f, 1.0f };
    colors[ImGuiCol_TextDisabled] = ImVec4{ 0.5f, 0.5f, 0.5f, 1.0f };

    // Headers
    colors[ImGuiCol_Header] = ImVec4{ 0.13f, 0.13f, 0.17, 1.0f };
    colors[ImGuiCol_HeaderHovered] = ImVec4{ 0.19f, 0.2f, 0.25f, 1.0f };
    colors[ImGuiCol_HeaderActive] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };

    // Buttons
    colors[ImGuiCol_Button] = ImVec4{ 0.13f, 0.13f, 0.17, 1.0f };
    colors[ImGuiCol_ButtonHovered] = ImVec4{ 0.19f, 0.2f, 0.25f, 1.0f };
    colors[ImGuiCol_ButtonActive] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_CheckMark] = ImVec4{ 0.74f, 0.58f, 0.98f, 1.0f };

    // Popups
    colors[ImGuiCol_PopupBg] = ImVec4{ 0.1f, 0.1f, 0.13f, 0.92f };

    // Slider
    colors[ImGuiCol_SliderGrab] = ImVec4{ 0.44f, 0.37f, 0.61f, 0.54f };
    colors[ImGuiCol_SliderGrabActive] = ImVec4{ 0.74f, 0.58f, 0.98f, 0.54f };

    // Frame BG
    colors[ImGuiCol_FrameBg] = ImVec4{ 0.13f, 0.13, 0.17, 1.0f };
    colors[ImGuiCol_FrameBgHovered] = ImVec4{ 0.19f, 0.2f, 0.25f, 1.0f };
    colors[ImGuiCol_FrameBgActive] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };

    // Tabs
    colors[ImGuiCol_Tab] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_TabHovered] = ImVec4{ 0.24, 0.24f, 0.32f, 1.0f };
    colors[ImGuiCol_TabActive] = ImVec4{ 0.2f, 0.22f, 0.27f, 1.0f };
    colors[ImGuiCol_TabUnfocused] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };

    // Title
    colors[ImGuiCol_TitleBg] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_TitleBgActive] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };

    // Scrollbar
    colors[ImGuiCol_ScrollbarBg] = ImVec4{ 0.1f, 0.1f, 0.13f, 1.0f };
    colors[ImGuiCol_ScrollbarGrab] = ImVec4{ 0.16f, 0.16f, 0.21f, 1.0f };
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4{ 0.19f, 0.2f, 0.25f, 1.0f };
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4{ 0.24f, 0.24f, 0.32f, 1.0f };

    // Seperator
    colors[ImGuiCol_Separator] = ImVec4{ 0.44f, 0.37f, 0.61f, 1.0f };
    colors[ImGuiCol_SeparatorHovered] = ImVec4{ 0.74f, 0.58f, 0.98f, 1.0f };
    colors[ImGuiCol_SeparatorActive] = ImVec4{ 0.84f, 0.58f, 1.0f, 1.0f };

    // Resize Grip
    colors[ImGuiCol_ResizeGrip] = ImVec4{ 0.44f, 0.37f, 0.61f, 0.29f };
    colors[ImGuiCol_ResizeGripHovered] = ImVec4{ 0.74f, 0.58f, 0.98f, 0.29f };
    colors[ImGuiCol_ResizeGripActive] = ImVec4{ 0.84f, 0.58f, 1.0f, 0.29f };

    auto& style = ImGui::GetStyle();
    style.TabRounding = 4;
    style.ScrollbarRounding = 9;
    style.WindowRounding = 7;
    style.GrabRounding = 3;
    style.FrameRounding = 3;
    style.PopupRounding = 4;
    style.ChildRounding = 4;
}
enum class LUA_EXEC
{
    CHECK_ALIVE = 1033,
    ENABLE_DISABLE = 1044,
    CLAN_IGNORE = 1055,
    SET_SMOOTH = 1066,
    SET_COEF = 1077,
    SET_FOV = 1088,
    DRAW_FOV = 1099,
    HEADSHOT = 2011,
};
void ExecuteLua(LUA_EXEC cmd, std::string argument)
{
    HackInjectAvailable = true;
    char cmd_str[256]; memset(cmd_str, 0, sizeof(cmd_str));
    sprintf(cmd_str, xorstr_("%d"), (int)cmd);
    gLuaCode = cmd_str;
    gLuaArg = argument;
}
std::optional<HRESULT> on_present(const decltype(present_hook)& hook, IDirect3DDevice9* device_ptr, const RECT*, const RECT*, HWND wnd, const RGNDATA*)
{
    static bool ImGui_inited = false;
    if (!ImGui_inited)
    {
        ImGui::CreateContext();
        ApplyImGuiTheme();
        ImGuiIO& io = ImGui::GetIO();
        ImFontConfig fontCfg = ImFontConfig();
        io.DeltaTime = 1.0f / 60.0f;
        fontCfg.RasterizerMultiply = 1.0f;
        fontCfg.OversampleV = 1;
        fontCfg.OversampleH = fontCfg.OversampleV;
        fontCfg.PixelSnapH = true;
        ImWchar ranges[] = {
        0x0020, 0x007F, // Основной латинский диапазон
        0x0400, 0x0450, // Диапазон для русских символов, также включает некоторые украинские
        0x0454, 0x0454, // Добавляем символ "є"
        0x0456, 0x0456, // Добавляем символ "і"
        0x0457, 0x0457, // Добавляем символ "ї"
        0x0491, 0x0491, // Добавляем символ "ґ"
        0x0000 // Заканчиваем массив нулевым символом
        };
        io.Fonts->AddFontFromFileTTF(xorstr_("Shrift.otf"), 16.0f, &fontCfg, ranges);
        D3DXCreateTextureFromFileA(device_ptr, xorstr_("texture.jpg"), &texture);
        ImGui_ImplWin32_Init(**reinterpret_cast<HWND**>(0xC17054));
        ImGui_ImplDX9_Init(device_ptr);
        ImGui_inited = true;
    }
    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    if (ShowMenu)
    {
        POINT p; GetCursorPos(&p); ScreenToClient(gameWnd, &p);
        ImGui::GetForegroundDrawList()->AddTriangleFilled(ImVec2(p.x - 10, p.y), ImVec2(p.x, p.y + 10), ImVec2(p.x + 10, p.y), ImColor(185, 17, 17));
        ImGui::SetNextWindowSize(ImVec2(610, 380));
        char capWin[350]; memset(capWin, 0, sizeof(capWin));
        sprintf(capWin, xorstr_("Smooth Aimbot by DroidZero | build %s | t.me/ugta_cheats"), HACK_VER);
        ImGui::Begin(capWin, nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoCollapse);
        ImGui::Image(texture, ImVec2(610, 166));
        ImGui::BeginChild(xorstr_("main"), ImVec2(0, 0), true, ImGuiWindowFlags_NoScrollbar);
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if (isLuaAlive)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{ 0.0f, 183 / 255.0f, 141 / 255.0f, 1.0f });
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{ 0.0f, (183 - 20) / 255.0f, (141 - 20) / 255.0f, 1.0f });
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{ 0.0f, (183 + 20) / 255.0f, (141 + 20) / 255.0f, 1.0f });
            if (ImGui::Checkbox(cp1251_to_utf8(xorstr_("Enable aimbot")).c_str(), &AimEnabled))
            {
                std::thread exec_cmd(ExecuteLua, LUA_EXEC::ENABLE_DISABLE, xorstr_("NONE"));
                exec_cmd.detach();
            }
            ImGui::SameLine();
            if (ImGui::Checkbox(cp1251_to_utf8(xorstr_("No Spread")).c_str(), &NoSpread))
            {
                UpdateRegistryValue(xorstr_("NoSpread"), GetBoolVal(NoSpread));
                SetSpreadMultiplier(NoSpread ? 0.0f : 1.0f);
            }
            ImGui::SameLine();
            if (ImGui::Checkbox(cp1251_to_utf8(xorstr_("Ignore your team")).c_str(), &ClanIgnore))
            {
                UpdateRegistryValue(xorstr_("ClanIgnore"), GetBoolVal(ClanIgnore));
                std::thread exec_cmd(ExecuteLua, LUA_EXEC::CLAN_IGNORE, xorstr_("NONE"));
                exec_cmd.detach();
            }
            if (ImGui::Button(cp1251_to_utf8(xorstr_("Heal me")).c_str()))
            {
                DWORD PEDSELF = *(DWORD*)0xB6F5F0;
                *(float*)(PEDSELF + 0x540) = 200.0f;
            }
            ImGui::SameLine();
            if (ImGui::Button(cp1251_to_utf8(xorstr_("Armour")).c_str()))
            {
                DWORD PEDSELF = *(DWORD*)0xB6F5F0;
                *(float*)(PEDSELF + 0x548) = 100.0f;
            }
            ImGui::SameLine();
            if (ImGui::Button(cp1251_to_utf8(xorstr_("Add ammo")).c_str()))
            {
                CPed* ped = FindPlayerPed(-1);
                if (ped)
                {
                    for (short x = 0; x < 13; x++)
                    {
                        if (ped->m_aWeapons[x].m_nTotalAmmo != NULL) ped->GiveWeapon(ped->m_aWeapons[x].m_eWeaponType, 430, false);
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button(cp1251_to_utf8(xorstr_("Teleport on marker")).c_str()))
            {
                for (int i = 0; i < (0xAF * 0x28); i += 0x28)
                {
                    if (*(short*)(0xBA873D + i) == 4611)
                    {
                        DWORD rgba = *(DWORD*)(0xBA86F0 + 0x28 + i);
                        float* pos = (float*)(0xBA86F8 + 0x28 + i);
                        if (rgba == 0xFA6464FF)
                        {
                            CPed* ped = FindPlayerPed(-1);
                            if (ped != nullptr)
                            {
                                CVehicle* veh = FindPlayerVehicle(0, false);
                                float fix_z = *(pos + 2) + 2.0f;
                                if (veh != nullptr)
                                {
                                    fix_z += 3.5f;
                                    veh->SetPosn(CVector(*pos, *(pos + 1), fix_z));
                                    veh->m_vecMoveSpeed.x = 0.0f;
                                    veh->m_vecMoveSpeed.y = 0.0f;
                                    veh->m_vecMoveSpeed.z = 0.0f;
                                }
                                else ped->SetPosn(CVector(*pos, *(pos + 1), fix_z));
                            }
                        }
                    }
                }
            }
            const char* items0[] = { "100", "200", "300", "400", "500", "600", "700", "800", "900", "1000" };
            static const char* current_item0 = preloaded_fov.c_str();
            if (ImGui::BeginCombo(cp1251_to_utf8(xorstr_("FOV radius")).c_str(), current_item0))
            {
                for (int n = 0; n < IM_ARRAYSIZE(items0); n++)
                {
                    bool is_selected = (current_item0 == items0[n]);
                    if (ImGui::Selectable(items0[n], is_selected))
                    {
                        current_item0 = items0[n];
                        UpdateRegistryValue(xorstr_("FOV"), current_item0);
                        std::thread exec_cmd(ExecuteLua, LUA_EXEC::SET_FOV, current_item0);
                        exec_cmd.detach();
                        if (is_selected) ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }
            const char* items[] = { "0.0", "1.0", "2.0", "3.0", "4.0", "5.0", "6.0", "7.0", "8.0", "9.0", "10.0" };
            static const char* current_item = preloaded_smooth.c_str();
            if (ImGui::BeginCombo(cp1251_to_utf8(xorstr_("Smooth of aiming")).c_str(), current_item))
            {
                for (int n = 0; n < IM_ARRAYSIZE(items); n++)
                {
                    bool is_selected = (current_item == items[n]);
                    if (ImGui::Selectable(items[n], is_selected))
                    {
                        current_item = items[n]; 
                        UpdateRegistryValue(xorstr_("Smooth"), current_item);
                        std::thread exec_cmd(ExecuteLua, LUA_EXEC::SET_SMOOTH, current_item);
                        exec_cmd.detach();
                        if (is_selected) ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }
            const char* items2[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10" };
            static const char* current_item2 = preloaded_coeff.c_str();;
            if (ImGui::BeginCombo(cp1251_to_utf8(xorstr_("Prediction offset")).c_str(), current_item2))
            {
                for (int n = 0; n < IM_ARRAYSIZE(items2); n++)
                {
                    bool is_selected = (current_item2 == items2[n]);
                    if (ImGui::Selectable(items2[n], is_selected))
                    {
                        current_item2 = items2[n];
                        UpdateRegistryValue(xorstr_("Coeff"), current_item2);
                        std::thread exec_cmd(ExecuteLua, LUA_EXEC::SET_COEF, current_item2);
                        exec_cmd.detach();
                        if (is_selected) ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }
            if (ImGui::Checkbox(cp1251_to_utf8(xorstr_("Show FOV")).c_str(), &DrawFOV))
            {
                std::thread exec_cmd(ExecuteLua, LUA_EXEC::DRAW_FOV, xorstr_("NONE"));
                exec_cmd.detach();
            }
            ImGui::SameLine();
            if (ImGui::Checkbox(cp1251_to_utf8(xorstr_("Headshot (Sniper)")).c_str(), &Headshot))
            {
                std::thread exec_cmd(ExecuteLua, LUA_EXEC::HEADSHOT, xorstr_("NONE"));
                exec_cmd.detach();
            }
            ImGui::PopStyleColor(3);
        }
        else
        {
            ImGui::BulletText(cp1251_to_utf8(xorstr_("ERROR: Can`t inject aimbot code.\nPlease, restart your game and try again!")).c_str());
        }
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ImGui::EndChild();
        ImGui::End();
    }
    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
    return std::nullopt;
}