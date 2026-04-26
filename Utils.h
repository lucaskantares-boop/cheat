#pragma once
#define LOG_NAME xorstr_("SigTest.log")
#define HACK_VER xorstr_("0.0.0.2")
#ifndef _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#endif
#ifndef _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#endif
#pragma warning(disable : 4477)
#pragma warning(disable : 4244)
#pragma warning (disable : 4305)
#pragma warning (disable : 4018)
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES
#endif
#include "plugin.h"
#include "CPools.h"
#include "common.h"
#include "CGeneral.h"
#include "CDraw.h"
#include "CTrain.h"
#include "CWorld.h"
#include "CWeather.h"
#include "CClock.h"
#include "CRunningScript.h"
#include "extensions/ScriptCommands.h"
#include "CCam.h"
#include "CCamera.h"
#include "CStreaming.h"
using namespace plugin;
#include <Windows.h>
#include <stdio.h>
#include <direct.h>
#include <thread>
#include <string>
#include <algorithm>
#include "sigscan.h"
#include "resource.h"
#include "xorstr.h"
#include "Registry.h"
#include "kthook/kthook.hpp" //github.com/KiN4StAt/kthook
#include <D3dx9tex.h>
#pragma comment(lib, "D3dx9.lib")
#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#pragma comment(lib, "Winmm.lib")
#include "MinHook.h"
#pragma comment(lib, "libMinHook.x86.lib")
bool ShowMenu = false;
HWND gameWnd = nullptr;
bool AimEnabled = false;
bool NoSpread = true;
bool DrawFOV = false;
bool ClanIgnore = true;
bool isLuaAlive = false;
void *CLocalGUI = nullptr;
void *CoreECX = nullptr;
bool Headshot = true;
std::string preloaded_fov = xorstr_("300");
std::string preloaded_smooth = xorstr_("5.0");
std::string preloaded_coeff = xorstr_("5");
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
typedef void(__thiscall* ptrForceCursorVisible)(void* ECX, bool bVisible, bool bToggleControls);
ptrForceCursorVisible callForceCursorVisible = nullptr;
typedef int(__cdecl* ptrAddDebugHook)(void* luaVM);
ptrAddDebugHook callAddDebugHook = nullptr;
using lua_CFunction = int(__cdecl*)(void*);
#define LUA_GLOBALSINDEX (-10002)
typedef void(__cdecl* lua_pushcclosure)(void* L, lua_CFunction fn, int n);
lua_pushcclosure call_pushcclosure = nullptr;
typedef void(__cdecl* lua_setfield)(void* L, int idx, const char* k);
lua_setfield call_setfield = nullptr;
typedef void(__cdecl* lua_pushboolean)(void* L, int bValue);
lua_pushboolean call_pushboolean = nullptr;
typedef int(__cdecl* lua_toboolean)(void* L, int idx);
lua_toboolean call_toboolean = nullptr;
typedef int(__cdecl* lua_strlen)(void* L);
lua_strlen call_strlen = nullptr;
typedef const char* (__cdecl* lua_tostring)(void* L, int idx, unsigned int* len);
lua_tostring call_tostring = nullptr;
typedef void(__cdecl* lua_pushnumber)(void* L, long double n);
lua_pushnumber call_pushnumber = nullptr;
typedef void(__cdecl* lua_pushstring)(void* L, const char* s);
lua_pushstring call_pushstring = nullptr;
bool InjectAvailable = false;
bool HackInjectAvailable = false;
char inp_txt[256];
std::string gLuaCode = "";
std::string gLuaArg = "";
enum class LUA_CMD
{
	CALL_LUA = 1044,
};
void ExecuteLuaCommand(LUA_CMD cmd, std::string argument)
{
	HackInjectAvailable = true;
	char cmd_str[256]; memset(cmd_str, 0, sizeof(cmd_str));
	sprintf(cmd_str, "%d", (int)cmd);
	gLuaCode = cmd_str;
	gLuaArg = argument;
}

std::string cp1251_to_utf8(const char* str)
{
	std::string res;
	WCHAR* ures = NULL;
	char* cres = NULL;
	int result_u = MultiByteToWideChar(1251, 0, str, -1, 0, 0);
	if (result_u != 0)
	{
		ures = new WCHAR[result_u];
		if (MultiByteToWideChar(1251, 0, str, -1, ures, result_u))
		{
			int result_c = WideCharToMultiByte(CP_UTF8, 0, ures, -1, 0, 0, 0, 0);
			if (result_c != 0)
			{
				cres = new char[result_c];
				if (WideCharToMultiByte(CP_UTF8, 0, ures, -1, cres, result_c, 0, 0))
				{
					res = cres;
				}
			}
		}
	}
	delete[] ures, cres;
	return res;
}
std::string utf8_to_cp1251(const char* str)
{
	std::string res;
	WCHAR* ures = NULL;
	char* cres = NULL;
	int result_u = MultiByteToWideChar(CP_UTF8, 0, str, -1, 0, 0);
	if (result_u != 0)
	{
		ures = new WCHAR[result_u];
		if (MultiByteToWideChar(CP_UTF8, 0, str, -1, ures, result_u))
		{
			int result_c = WideCharToMultiByte(1251, 0, ures, -1, 0, 0, 0, 0);
			if (result_c != 0)
			{
				cres = new char[result_c];
				if (WideCharToMultiByte(1251, 0, ures, -1, cres, result_c, 0, 0))
				{
					res = cres;
				}
			}
		}
	}
	delete[] ures, cres;
	return res;
}

bool findStringIC(const std::string& strHaystack, const std::string& strNeedle)
{
	auto it = std::search(strHaystack.begin(), strHaystack.end(),
		strNeedle.begin(), strNeedle.end(),
		[](char ch1, char ch2) { return std::toupper(ch1) == std::toupper(ch2); });
	return (it != strHaystack.end());
}

void __stdcall LogInFile(std::string log_name, const char* log, ...)
{
	char hack_dir[600]; memset(hack_dir, 0, sizeof(hack_dir));
	_getcwd(hack_dir, sizeof(hack_dir)); char new_dir[600];
	memset(new_dir, 0, sizeof(new_dir));
	sprintf(new_dir, "%s\\%s", hack_dir, log_name.c_str());
	static bool once = false; if (!once)
	{
		FILE* hFile = fopen(new_dir, "rb");
		if (hFile) { fclose(hFile); DeleteFileA(new_dir); }
		once = true;
	}
	FILE* hFile = fopen(new_dir, "a+");
	if (hFile)
	{
		time_t t = std::time(0); tm* now = std::localtime(&t);
		char tmp_stamp[600]; memset(tmp_stamp, 0, sizeof(tmp_stamp));
		sprintf(tmp_stamp, "[%d:%d:%d]", now->tm_hour, now->tm_min, now->tm_sec);
		strcat(tmp_stamp, std::string(" " + std::string(log)).c_str());
		va_list arglist; va_start(arglist, log); vfprintf(hFile, tmp_stamp, arglist);
		va_end(arglist); fclose(hFile);
	}
}

void SetSpreadMultiplier(float fltMultiplier)
{
    *reinterpret_cast<float*>(0x008D6114) = fltMultiplier / 20.00F;
}

DWORD MakeJump(const DWORD jmp_address, const DWORD hookAddr, BYTE* prologue, const size_t prologue_size)
{
	DWORD old_prot = 0x0;
	if (prologue == nullptr) return 0x0;
	VirtualProtect((void*)jmp_address, prologue_size, PAGE_EXECUTE_READWRITE, &old_prot);
	memcpy(prologue, (void*)jmp_address, prologue_size);
	BYTE addrToBYTEs[5] = { 0xE9, 0x90, 0x90, 0x90, 0x90 };
	DWORD JMPBYTEs = (hookAddr - jmp_address - 5);
	memcpy(&addrToBYTEs[1], &JMPBYTEs, 4);
	memcpy((void*)jmp_address, addrToBYTEs, 5);
	PVOID Trampoline = VirtualAlloc(0, (5 + (prologue_size - 5)), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (Trampoline == nullptr) return 0x0;
	BYTE TrampolineBYTEs[5] = { 0xE9, 0x90, 0x90, 0x90, 0x90 };
	if (prologue_size > 5)
	{
		BYTE nop[] = { 0x90 };
		for (BYTE x = 0; x < (prologue_size - 5); x++) memcpy((void*)(jmp_address + 0x5 + x), nop, 1);
		memcpy(Trampoline, &prologue[3], (prologue_size - 3));
		DWORD Delta = (jmp_address + prologue_size) - (((DWORD)Trampoline + (prologue_size - 3)) + 5);
		memcpy(&TrampolineBYTEs[1], &Delta, 4);
		memcpy((void*)((DWORD)Trampoline + (prologue_size - 3)), TrampolineBYTEs, 5);
	}
	else
	{
		DWORD Delta = (jmp_address + prologue_size) - ((DWORD)Trampoline + 5);
		memcpy(&TrampolineBYTEs[1], &Delta, 4);
		memcpy(Trampoline, TrampolineBYTEs, 5);
	}
	VirtualProtect((void*)jmp_address, prologue_size, old_prot, 0);
	return (DWORD)Trampoline;
}

bool RestorePrologue(DWORD addr, BYTE* prologue, size_t prologue_size)
{
	if (prologue == nullptr) return false;
	DWORD old_prot = 0;
	VirtualProtect((void*)addr, prologue_size, PAGE_EXECUTE_READWRITE, &old_prot);
	memcpy((void*)addr, prologue, prologue_size);
	VirtualProtect((void*)addr, prologue_size, old_prot, &old_prot);
	return true;
}
HANDLE DropResource(const char* file_path, const char* RCID, LPCSTR resType)
{
	HRSRC hResource = FindResourceA(GetModuleHandleA(xorstr_("Reya.dll")), RCID, resType);
	if (hResource == 0) return 0;
	HGLOBAL hFileResource = LoadResource(GetModuleHandleA(xorstr_("Reya.dll")), hResource);
	if (hFileResource == 0) return 0;
	LPVOID lpFile = LockResource(hFileResource);
	if (lpFile == 0) return 0;
	DWORD dwSize = SizeofResource(GetModuleHandleA(xorstr_("Reya.dll")), hResource);
	if (dwSize == 0) return 0;
	HANDLE hFile = CreateFileA(file_path, GENERIC_READ | GENERIC_WRITE, 0, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	HANDLE hFilemap = CreateFileMappingA(hFile, NULL, PAGE_READWRITE, 0, dwSize, NULL);
	if (hFilemap == 0) { return 0; }
	LPVOID lpBaseAddress = MapViewOfFile(hFilemap, FILE_MAP_WRITE, 0, 0, 0);
	CopyMemory(lpBaseAddress, lpFile, dwSize);
	UnmapViewOfFile(lpBaseAddress); CloseHandle(hFilemap); CloseHandle(hFile);
	SetFileAttributesA(file_path, FILE_ATTRIBUTE_SYSTEM + FILE_ATTRIBUTE_HIDDEN);
	return hFile;
}
WORD GetCurrentWeaponID(CPed* ped, BYTE slot)
{
	if (ped == nullptr) return 0;
	return (WORD)ped->m_aWeapons[slot].m_eWeaponType;
}
int __cdecl aimWrapper(void* luaVM)
{
	CPed* my_ped = FindPlayerPed(-1);
	if (my_ped == nullptr) return 1;
	unsigned int slimit = 100;
	BYTE slot = my_ped->m_nActiveWeaponSlot;
	std::string x_str = call_tostring(luaVM, 1, &slimit);
	std::string y_str = call_tostring(luaVM, 2, &slimit);
	std::string z_str = call_tostring(luaVM, 3, &slimit);
	std::string s_smooth = call_tostring(luaVM, 4, &slimit);
	float Smooth = (float)std::stof(s_smooth);
	float x = 0.0f; float y = 0.0f; float z = 0.0f;
	x = (float)std::stof(x_str);
	y = (float)std::stof(y_str);
	z = (float)std::stof(z_str);
	CVector vecOrigin = *TheCamera.GetGameCamPosition();
	CVector vecTarget = CVector(x, y, z);
	CVector vecVector = vecOrigin - vecTarget;
	float fFix = 0.f, fVecX = 0.f, fZ = 0.f, fX = 0.f;
	if (TheCamera.m_aCams[0].m_nMode == 53 || TheCamera.m_aCams[0].m_nMode == 55)
	{
		float fMult = tan(TheCamera.FindCamFOV() / 2.0f * 0.017453292f);
		fZ = M_PI - atan2(1.0f, fMult * ((1.0f - CCamera::m_f3rdPersonCHairMultY * 2.0f) * (1.0f / CDraw::ms_fAspectRatio)));
		fX = M_PI - atan2(1.0f, fMult * (CCamera::m_f3rdPersonCHairMultX * 2.0f - 1.0f));
	}
	else fX = fZ = M_PI / 2;
	BYTE byteWeapon = GetCurrentWeaponID(my_ped, slot);
	if (byteWeapon >= 22 && byteWeapon <= 29 || byteWeapon == 32) fFix = 0.04253f;
	else if (byteWeapon == 30 || byteWeapon == 31) fFix = 0.028f;
	else if (byteWeapon == 33) fFix = 0.01897f;
	float fDistX = sqrt(vecVector.x * vecVector.x + vecVector.y * vecVector.y);
	if (vecVector.x <= 0.0 && vecVector.y >= 0.0 || vecVector.x >= 0.0 && vecVector.y >= 0.0)
		fVecX = (acosf(vecVector.x / fDistX) + fFix) - TheCamera.m_aCams[0].m_fHorizontalAngle;
	if (vecVector.x >= 0.0 && vecVector.y <= 0.0 || vecVector.x <= 0.0 && vecVector.y <= 0.0)
		fVecX = (-acosf(vecVector.x / fDistX) + fFix) - TheCamera.m_aCams[0].m_fHorizontalAngle;
	float fSmoothX = fVecX / Smooth;
	if (fSmoothX > -1.0 && fSmoothX < 0.5 && fVecX > -2.0 && fVecX < 2.0) TheCamera.m_aCams[0].m_fHorizontalAngle += fSmoothX;
	// x + y aiming (smooth lock)
	float fDistZ = sqrt(vecVector.x * vecVector.x + vecVector.y * vecVector.y);
	float fSmoothZ = (atan2f(fDistZ, vecVector.z) - fZ - TheCamera.m_aCams[0].m_fVerticalAngle) / Smooth;
	TheCamera.m_aCams[0].m_fVerticalAngle += fSmoothZ;
	return 1;
}
void DelayedAction(int code, std::string arg, int delay)
{
	Sleep(delay);
	HackInjectAvailable = true;
	char cmd_str[256]; memset(cmd_str, 0, sizeof(cmd_str));
	sprintf(cmd_str, xorstr_("%d"), code);
	gLuaCode = cmd_str;
	gLuaArg = arg;
}
void UpdateDelayedLua(int code, std::string arg, int delay)
{
	std::thread exec_cmd(DelayedAction, code, arg, delay);
	exec_cmd.detach();
}
void LoadRegistryValues()
{
	CEasyRegistry *reg = new CEasyRegistry(HKEY_CURRENT_USER, xorstr_("Software\\SM00THY3V2"), true);
	if (reg != nullptr)
	{
		int is_saved = reg->ReadInteger("is_saved");
		if (is_saved == 911)
		{
			NoSpread = (bool)reg->ReadInteger("NoSpread");
			if (NoSpread) SetSpreadMultiplier(0.0f);
			ClanIgnore = (bool)reg->ReadInteger("ClanIgnore");
			if (!ClanIgnore) UpdateDelayedLua(1055, xorstr_("NONE"), 1);
			preloaded_fov = reg->ReadString("FOV");
			UpdateDelayedLua(1088, preloaded_fov, 200);
			preloaded_smooth = reg->ReadString("Smooth");
			UpdateDelayedLua(1066, preloaded_smooth, 400);
			preloaded_coeff = reg->ReadString("Coeff");
			UpdateDelayedLua(1077, preloaded_coeff, 600);
			Headshot = (bool)reg->ReadInteger("Headshot");
			if (!Headshot) UpdateDelayedLua(2011, xorstr_("NONE"), 800);
		}
		else
		{
			reg->WriteInteger("is_saved", 911);
			reg->WriteInteger("NoSpread", 1);
			reg->WriteInteger("ClanIgnore", 1);
			reg->WriteString("FOV", xorstr_("300"));
			reg->WriteString("Smooth", xorstr_("5.0"));
			reg->WriteString("Coeff", xorstr_("5"));
			reg->WriteInteger("Headshot", 1);
		}
		delete reg;
	}
}
int SafeCast(std::string val)
{
	int cmd_val = 0;
	try
	{
		cmd_val = std::stoi(val);
	}
#pragma warning(suppress: 4101)
	catch (const std::invalid_argument& ia)
	{
		cmd_val = 0;
	}
#pragma warning(suppress: 4101)
	catch (const std::out_of_range& oor)
	{
		cmd_val = 0;
	}
	return cmd_val;
}
std::string GetBoolVal(bool val)
{
		return val ? xorstr_("1") : xorstr_("0");
}
void UpdateRegistryValue(std::string key, std::string value)
{
	CEasyRegistry* reg = new CEasyRegistry(HKEY_CURRENT_USER, xorstr_("Software\\SM00THY3V2"), true);
	if (reg != nullptr)
	{
		if (findStringIC(key, "NoSpread")) reg->WriteInteger("NoSpread", SafeCast(value));
		if (findStringIC(key, "ClanIgnore")) reg->WriteInteger("ClanIgnore", SafeCast(value));
		if (findStringIC(key, "Headshot")) reg->WriteInteger("Headshot", SafeCast(value));
		if (!findStringIC(key, "NoSpread") && !findStringIC(key, "ClanIgnore") && !findStringIC(key, "Headshot"))
		{
			reg->WriteString(key.c_str(), value.c_str());
		}
		reg->WriteInteger("is_saved", 911);
		delete reg;
	}
}