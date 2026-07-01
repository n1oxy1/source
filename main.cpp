#include "main.h"
#include "fivem_cheat.h"
#include "cheat/memory.h"
// https://discord.authguards.com/
// https://authguards.com/
static bool checkboxes[100];
static int slider_int[60];
float color_edit[10][4];
static int combo[30];
static int keybind[100];
static int keybind_mode[100];

const char* combo_list[] = { "Automatic Rifle", "Thompson", "Revolver", "Bow", "Knife" };
static int iTabs;
static int iSubTabs;

#include "directx_blur.h"
#include "loader.h"

static float menu_alpha = 0.1f;
static bool menu_active = true;
// https://discord.authguards.com/
// https://authguards.com/

#include <random>
// https://discord.authguards.com/
// https://authguards.com/

#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")
#include <d3d11.h>
#include <tchar.h>


static bool g_showDiscordAvatar = true;



// Forward declarations for Discord avatar functions
#include <fstream> // this is for file operations
#include <filesystem> // this is for filesystem operations
#include <regex> // this is for regex parsing
#include <sstream> // this is for stringstream
#include <wininet.h> // this is for HTTP requests
#pragma comment(lib, "wininet.lib")
#include "json.hpp" // this is for JSON parsing
#include <thread>

// Discord avatar management
namespace DiscordAvatar {
	int gif_current_frame_index = 0;
	ID3D11ShaderResourceView* GetAvatarTexture() { return nullptr; }
	ID3D11ShaderResourceView* GetDecorationTexture() { return nullptr; }
	bool IsGif() { return false; }
	int GetGifFrameCount() { return 1; }
	int GetGifFramesPerRow() { return 1; }
	int GetCurrentFrameIndex() { return 0; }
	bool LoadDiscordAvatar() { return false; }
}

// (WinMain is provided in separate source file `winmain_stub.cpp`.)

namespace custom
{
	void BindBox(const char* label, bool* v, int* key, int* key_mode)
	{
		custom::MiniBind("Minibind", key, key_mode);
		ImGui::SameLine(0); ImGui::SetCursorPosX(ImGui::GetStyle().WindowPadding.x);
		custom::Checkbox("Aimbots", v);
	}
}

int main(int, char**)
{
	// Create memory helper and attach to FiveM process
	Memory mem;

	// Try to attach to FiveM process (pattern: FiveM_*_GTAProcess.exe)
	// We'll enumerate processes to find one matching the pattern
	HWND fivem_hwnd = nullptr;
	DWORD fivem_pid = 0;

	PROCESSENTRY32W entry{};
	entry.dwSize = sizeof(entry);
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (snap != INVALID_HANDLE_VALUE) {
		if (Process32FirstW(snap, &entry)) {
			do {
				// Check if process name matches pattern: FiveM_*_GTAProcess.exe
				wchar_t* fname = wcsrchr(entry.szExeFile, L'\\');
				if (!fname) fname = entry.szExeFile;
				else fname++;

				if (wcsstr(fname, L"FiveM_") && wcsstr(fname, L"_GTAProcess.exe")) {
					fivem_pid = entry.th32ProcessID;
					break;
				}
			} while (Process32NextW(snap, &entry));
		}
		CloseHandle(snap);
	}

	if (!fivem_pid) {
		::MessageBoxW(nullptr, L"FiveM (FiveM_*_GTAProcess.exe) not found!\nPlease open FiveM first.", L"Error", MB_OK | MB_ICONERROR);
		return 1;
	}

	// Get FiveM window handle from PID
	HWND hwnd_search = nullptr;
	do {
		hwnd_search = FindWindowEx(nullptr, hwnd_search, nullptr, nullptr);
		if (hwnd_search) {
			DWORD pid = 0;
			GetWindowThreadProcessId(hwnd_search, &pid);
			if (pid == fivem_pid) {
				fivem_hwnd = hwnd_search;
				break;
			}
		}
	} while (hwnd_search);

	if (!fivem_hwnd) {
		::MessageBoxW(nullptr, L"FiveM window not found!", L"Error", MB_OK | MB_ICONERROR);
		return 1;
	}

	// Get FiveM window size and position
	RECT fivem_rect;
	::GetWindowRect(fivem_hwnd, &fivem_rect);
	int fivem_width = fivem_rect.right - fivem_rect.left;
	int fivem_height = fivem_rect.bottom - fivem_rect.top;

	WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"ImGui Example", nullptr };
	::RegisterClassExW(&wc);
	HWND hwnd = ::CreateWindowW(wc.lpszClassName, L"Dear ImGui DirectX11 Example", WS_POPUP, fivem_rect.left, fivem_rect.top, fivem_width, fivem_height, nullptr, nullptr, wc.hInstance, nullptr);

	if (!CreateDeviceD3D(hwnd))
	{
		CleanupDeviceD3D();
		::UnregisterClassW(wc.lpszClassName, wc.hInstance);
		return 1;
	}

	::ShowWindow(hwnd, SW_SHOWDEFAULT);
	::UpdateWindow(hwnd);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

	ImFontConfig cfg;
	cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_NoHinting | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor;;

	// Vermeide Narrowing-Warnungen bei ImWchar-Initialisierung
	static ImWchar icomoon_ranges[] = { static_cast<ImWchar>(0x1), static_cast<ImWchar>(0x10FFFD), static_cast<ImWchar>(0) };

	static ImFontConfig icomoon_config;
	icomoon_config.OversampleH = icomoon_config.OversampleV = 1;
	icomoon_config.MergeMode = true;
	icomoon_config.GlyphOffset.y = 2;

	// Fonts: Daten sind als "const unsigned char[]" eingebettet -> Cast auf "void*" erforderlich
	// AddFontFromMemoryTTF Signatur: (void* fontData, int fontSize, float size_pixels, const ImFontConfig* cfg, const ImWchar* glyph_ranges)
	io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsRegular)),
		static_cast<int>(sizeof(PoppinsRegular)),
		20.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	// Für Base85-compressed-Daten erwartet die Funktion "const char*"
	io.Fonts->AddFontFromMemoryCompressedBase85TTF(reinterpret_cast<const char*>(icomoon_compressed_data_base85), 18.0f, &icomoon_config, icomoon_ranges);

	font::esp_font = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsRegular)),
		static_cast<int>(sizeof(PoppinsRegular)),
		17.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	font::regular_m = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsMedium)),
		static_cast<int>(sizeof(PoppinsMedium)),
		21.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	font::regular_l = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsMedium)),
		static_cast<int>(sizeof(PoppinsMedium)),
		41.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	font::s_inter_semibold = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsSemiBold)),
		static_cast<int>(sizeof(PoppinsSemiBold)),
		17.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	font::bold_font = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsBold)),
		static_cast<int>(sizeof(PoppinsBold)),
		23.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	io.Fonts->AddFontFromMemoryCompressedBase85TTF(reinterpret_cast<const char*>(icomoon_compressed_data_base85), 32.0f, &icomoon_config, icomoon_ranges);

	font::inter_medium = io.Fonts->AddFontFromMemoryTTF(
		const_cast<void*>(static_cast<const void*>(PoppinsMedium)),
		static_cast<int>(sizeof(PoppinsMedium)),
		17.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);
	//font::icomoon_page = io.Fonts->AddFontFromMemoryTTF(icomoon_page, sizeof(icomoon_page), 28.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
	//font::icomoon_logo = io.Fonts->AddFontFromMemoryTTF(icomoon_page, sizeof(icomoon_page), 30.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
	//font::icon_notify = io.Fonts->AddFontFromMemoryTTF(icon_notify, sizeof(icon_notify), 17.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());

	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

	bool show_demo_window = true;
	bool show_another_window = false;
	ImVec4 clear_color = ImColor(0, 0, 0, 255);

	D3DX11_IMAGE_LOAD_INFO info; ID3DX11ThreadPump* pump{ nullptr };
	// D3DX11CreateShaderResourceViewFromMemory nimmt SIZE_T / UINT64 als Size; explizite Casts entfernen Warnungen
	if (texture::preview_slow == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, preview_slow, static_cast<SIZE_T>(sizeof(preview_slow)), &info, pump, &texture::preview_slow, 0);

	if (texture::logotype_image == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, logotype, static_cast<SIZE_T>(sizeof(logotype)), &info, pump, &texture::logotype_image, 0);

	ImGuiStyle& s = ImGui::GetStyle();
	s.FramePadding = ImVec2(18, 10);
	s.ItemSpacing = ImVec2(4, 10);
	s.FrameRounding = 2.f;
	s.WindowRounding = 20.f;
	s.WindowBorderSize = 0.f;
	s.PopupBorderSize = 0.f;
	s.WindowPadding = ImVec2(20, 20);
	s.ChildBorderSize = 1.f;
	s.Colors[ImGuiCol_Border] = ImVec4(0.f, 0.f, 0.f, 0.f);
	s.Colors[ImGuiCol_Separator] = ImVec4(1.f, 1.f, 1.f, 0.2f);
	s.Colors[ImGuiCol_BorderShadow] = ImVec4(0.f, 0.f, 0.f, 0.f);
	s.WindowShadowSize = 0;
	s.PopupRounding = 5.f;
	s.ScrollbarSize = 1;
	s.SeparatorTextPadding = ImVec2(10, 10);

	std::vector<s_tab> tabs_info;

	tabs_info.push_back({ "Aimbot",  {"Silent Aim"} });
	tabs_info.push_back({ "Visuals", {"ESP", "Overlay"} });
	tabs_info.push_back({ "Misc",    {"Misc", "Config"} });

	g_cheat.StartUpdateThread();


	c_tabs p_tabs(tabs_info);
	c_animated_bg p_animated_bg;
	CNotifications p_notif;

	bool done = false;
	while (!done)
	{

		MSG msg;
		while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
		{
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
			if (msg.message == WM_QUIT)
				done = true;
		}
		if (done) break;

		if (g_ResizeWidth != 0 && g_ResizeHeight != 0)
		{
			CleanupRenderTarget();
			g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
			g_ResizeWidth = g_ResizeHeight = 0;
			CreateRenderTarget();
		}

		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		NewFrame();

		LoadImages();

		// Get current display size (FiveM window size)
		ImVec2 display_size = ImGui::GetIO().DisplaySize;

		// Show loader screen or main UI
		bool loader_done = loader::Draw(display_size.x, display_size.y);

		if (!loader_done) {
			// Loader is still running - don't show background or UI
		} else {
			// Loader finished - show main UI
			// No background - fully transparent

			ImGui::SetNextWindowSize(c::bg::size);
			Begin("M1LL3X", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBackground);
		{
			if (ImGui::IsKeyPressed(ImGuiKey_Insert))
				menu_active = !menu_active;

			c::anim::speed = ImGui::GetIO().DeltaTime * 14.f;
			c::second_color = utils::GetDarkColor(c::main_color);

			const ImVec2& pos = ImGui::GetWindowPos();
			const ImVec2& region = ImGui::GetContentRegionMax();
			const ImVec2& spacing = s.ItemSpacing;


			menu_alpha = ImLerp(menu_alpha, menu_active ? 1.f : 0.1f, c::anim::speed);


			//s.Alpha = menu_alpha;

			static int current_frame = 0;

			static float frame_offset = 0.f;
			static float static_frame_offset = 0.01111111111f;

			frame_offset = current_frame * static_frame_offset;

			draw_background_blur(GetBackgroundDrawList(), g_pSwapChain, g_pd3dDevice, g_pd3dDeviceContext, pos, pos + c::bg::size, c::bg::rounding);

			GetBackgroundDrawList()->AddRectFilled(pos, pos + c::bg::size, utils::GetColorWithAlpha(c::window_bg_color, c::window_bg_color.Value.w * s.Alpha), c::bg::rounding);


            // left tab
			//GetBackgroundDrawList()->AddRectFilled(pos, pos + ImVec2(180, c::bg::size.y), GetColorU32(c::child::background), c::bg::rounding, ImDrawFlags_RoundCornersLeft);
			GetBackgroundDrawList()->AddText(pos + ImVec2(15, c::bg::size.y - 35), c::text::label::col_default, "dev build 24.03");
			// left tab

			//top block
			GetBackgroundDrawList()->AddRectFilled(pos, pos + ImVec2(c::bg::size.x, 70), GetColorU32(c::child::background), c::bg::rounding, ImDrawFlags_RoundCornersTopRight);

			PushFont(font::bold_font);
			GetBackgroundDrawList()->AddText(utils::center_text(pos, pos + ImVec2(70, 70), ICON_FIRE_FILL) + ImVec2(0, 4.5f), main_color, ICON_FIRE_FILL);
            GetBackgroundDrawList()->AddText(ImVec2(pos.x + 60, utils::center_text(pos, pos + ImVec2(70, 70), "LineFlow").y), c::text::label::active, "LineFlow");
			PopFont();

			// Discord avatar (load + draw) - can be toggled in Misc
			if (g_showDiscordAvatar) {
				// Try to load Discord avatar (runs in background, checks for texture creation every frame)
				DiscordAvatar::LoadDiscordAvatar(); // This will only start loading once, but checks for texture creation every frame

				// Display Discord avatar with GIF animation support
				ID3D11ShaderResourceView* avatarTex = DiscordAvatar::GetAvatarTexture();
				if (avatarTex == nullptr) {
					avatarTex = texture::default_avatar_image; // Fallback to default
				}

				// Try get decoration texture (only show if Discord avatar is enabled)
				ID3D11ShaderResourceView* decoTex = DiscordAvatar::GetDecorationTexture();
				if (DiscordAvatar::IsGif() && avatarTex != nullptr) {
					// Animate GIF sprite sheet - use all frames dynamically
					const float gif_frameLength = 1.f / 10.f; // 10 FPS
					static float gif_frameTimer = gif_frameLength;

					// Get frame count and calculate grid size dynamically
					int total_frames = DiscordAvatar::GetGifFrameCount();
					if (total_frames <= 1) total_frames = 9; // Fallback if not set

					// Calculate grid dimensions (square-ish grid)
					int cols = static_cast<int>(ceil(sqrt(static_cast<float>(total_frames))));
					int rows = static_cast<int>(ceil(static_cast<float>(total_frames) / cols));

					// Get current frame index (0 to total_frames-1)
					int frame_idx = DiscordAvatar::gif_current_frame_index;
					if (frame_idx >= total_frames) frame_idx = 0; // Safety check

					// Calculate row and column - frames arranged row-first
					int row = frame_idx / cols;
					int col = frame_idx % cols;

					// UV coordinates for this specific frame
					float cell_width = 1.0f / cols;
					float cell_height = 1.0f / rows;
					float uv0_x = col * cell_width;
					float uv0_y = row * cell_height;
					float uv1_x = uv0_x + cell_width;
					float uv1_y = uv0_y + cell_height;

					// Advance to next frame smoothly
					gif_frameTimer -= ImGui::GetIO().DeltaTime;
					if (gif_frameTimer <= 0.f) {
						gif_frameTimer = gif_frameLength;
						DiscordAvatar::gif_current_frame_index = (DiscordAvatar::gif_current_frame_index + 1) % total_frames;
					}

					ImVec2 avatar_min(pos.x + c::bg::size.x - 55, pos.y + 15);
					ImVec2 avatar_max(pos.x + c::bg::size.x - 15, pos.y + 55);
					float avatar_rounding = (avatar_max.x - avatar_min.x) * 0.5f;
					ImGui::GetBackgroundDrawList()->AddImageRounded(
						avatarTex,
						avatar_min,
						avatar_max,
						ImVec2(uv0_x, uv0_y),
						ImVec2(uv1_x, uv1_y),
						IM_COL32_WHITE,
						avatar_rounding
					);
					// Overlay decoration if available (slightly larger, no rounding so edges aren't clipped)
					if (decoTex != nullptr) {
						ImVec2 deco_min = avatar_min - ImVec2(3.f, 3.f);
						ImVec2 deco_max = avatar_max + ImVec2(3.f, 3.f);
						ImGui::GetBackgroundDrawList()->AddImage(
							decoTex,
							deco_min,
							deco_max,
							ImVec2(0, 0),
							ImVec2(1, 1),
							IM_COL32_WHITE
						);
					}
				}
				else {
					// Static image (PNG or default)
					ImVec2 avatar_min(pos.x + c::bg::size.x - 55, pos.y + 15);
					ImVec2 avatar_max(pos.x + c::bg::size.x - 15, pos.y + 55);
					float avatar_rounding = (avatar_max.x - avatar_min.x) * 0.5f; // make it a circle
					ImGui::GetBackgroundDrawList()->AddImageRounded(
						avatarTex,
						avatar_min,
						avatar_max,
						ImVec2(0, 0),
						ImVec2(1, 1),
						IM_COL32_WHITE,
						avatar_rounding
					);
					// Overlay decoration if available (slightly larger, no rounding so edges aren't clipped)
					if (decoTex != nullptr) {
						ImVec2 deco_min = avatar_min - ImVec2(3.f, 3.f);
						ImVec2 deco_max = avatar_max + ImVec2(3.f, 3.f);
						ImGui::GetBackgroundDrawList()->AddImage(
							decoTex,
							deco_min,
							deco_max,
							ImVec2(0, 0),
							ImVec2(1, 1),
							IM_COL32_WHITE
						);
					}
				}
			}
			else {
				// Show default avatar when Discord avatar is disabled (no Discord avatar, no decoration)
				if (texture::default_avatar_image != nullptr) {
					ImVec2 avatar_min(pos.x + c::bg::size.x - 55, pos.y + 15);
					ImVec2 avatar_max(pos.x + c::bg::size.x - 15, pos.y + 55);
					float avatar_rounding = (avatar_max.x - avatar_min.x) * 0.5f; // make it a circle
					ImGui::GetBackgroundDrawList()->AddImageRounded(
						texture::default_avatar_image,
						avatar_min,
						avatar_max,
						ImVec2(0, 0),
						ImVec2(1, 1),
						IM_COL32_WHITE,
						avatar_rounding
					);
				}
			}


            GetBackgroundDrawList()->AddText(pos + ImVec2(c::bg::size.x - 70 - CalcTextSize(":D").x, 18), c::text::label::active, ":D");

			PushFont(font::esp_font);
            GetBackgroundDrawList()->AddText(pos + ImVec2(c::bg::size.x - 70 - CalcTextSize("Administrator").x, 37), c::text::label::col_default, "Administrator");
			PopFont();

			// top block


			p_tabs.DrawTabs();

			// ============================================================
			//  TAB 0: Silent Aim
			// ============================================================
			if (p_tabs.IsTabActive(0))
			{
				static const char* aim_bone_list[] = { "Head", "Neck", "Chest", "Pelvis" };
				static const char* aim_key_list[] = { "RMB (Right Mouse)", "LMB (Left Mouse)", "SHIFT", "CTRL", "ALT" };
				static int aim_key_vk[] = { VK_RBUTTON, VK_LBUTTON, VK_SHIFT, VK_CONTROL, VK_MENU };
				static int aim_key_idx = 0;

				ImGui::SetCursorPos(ImVec2(200.f, 85 + page_offset));
				float half_w = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
				float full_h = 450.f;

				// ---------- Left panel: main silent aim settings ----------
				custom::Child("Silent Aim##sa_l", ImVec2(half_w, full_h), true);
				{
					custom::Checkbox("Enable Silent Aim", &g_cheat.silentAim.enabled);

					// FOV
					static float fov_tmp = g_cheat.silentAim.fov;
					if (custom::SliderFloat("FOV (degrees)", &fov_tmp, 1.f, 45.f))
						g_cheat.silentAim.fov = fov_tmp;

					// Miss chance
					static float miss_tmp = g_cheat.silentAim.missChance;
					if (custom::SliderFloat("Miss Chance (%%)", &miss_tmp, 0.f, 100.f))
						g_cheat.silentAim.missChance = miss_tmp;

					// Aim bone
					if (custom::Combo("Aim Bone", &g_cheat.silentAim.aimBone, aim_bone_list, 4))
					{ /* automatically saved */
					}

					// Aim key
					if (custom::Combo("Aim Key", &aim_key_idx, aim_key_list, 5))
						g_cheat.silentAim.aimKey = aim_key_vk[aim_key_idx];

					custom::Checkbox("Draw FOV Circle", &g_cheat.silentAim.drawFov);
					custom::ColorEdit4("FOV Color", &g_cheat.silentAim.fovColor.x, picker_flags);
				}
				custom::EndChild();

				ImGui::SameLine(0, ImGui::GetStyle().ItemSpacing.x * 3);

				// ---------- Right panel: status / info ----------
				custom::Child("Status##sa_r", ImVec2(half_w, full_h), true);
				{
					ImGui::PushFont(font::regular_m);
					ImGui::TextColored(ImVec4(1, 1, 1, 1), "FiveM Status");
					ImGui::PopFont();

					ImGui::Spacing();

					if (g_cheat.attached)
						ImGui::TextColored(ImVec4(0, 1, 0, 1), "  Attached to FiveM");
					else
						ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "  Searching for FiveM...");

					ImGui::Spacing();

					{
						std::lock_guard<std::mutex> lk(g_cheat.dataMutex);
						char buf[64];
						snprintf(buf, 64, "Players visible: %d", g_cheat.playerCount);
						ImGui::Text("%s", buf);
					}

					ImGui::Spacing();
					ImGui::PushFont(font::esp_font);
					ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.f),
						"Hold aim key over enemy\n"
						"to activate silent aim.\n\n"
						"The bullet will be\n"
						"redirected to the target\n"
						"bone silently.");
					ImGui::PopFont();
				}
				custom::EndChild();
			}

			// ============================================================
			//  TAB 1: ESP
			// ============================================================
			if (p_tabs.IsTabActive(1))
			{
				ImGui::SetCursorPos(ImVec2(200.f, 85 + page_offset));
				float half_w = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
				float full_h = 450.f;

				static const char* box_style_list[] = { "Full Box", "Corner Box" };

				// ---------- Left: toggles ----------
				custom::Child("ESP Settings##esp_l", ImVec2(half_w, full_h), true);
				{
					custom::Checkbox("Enable ESP", &g_cheat.esp.enabled);
					custom::Checkbox("Box ESP", &g_cheat.esp.showBox);
					custom::Checkbox("Skeleton", &g_cheat.esp.showSkeleton);
					custom::Checkbox("Name", &g_cheat.esp.showName);
					custom::Checkbox("Health Bar", &g_cheat.esp.showHealthBar);
					custom::Checkbox("Tracer Lines", &g_cheat.esp.showTracer);
					custom::Checkbox("Armor Bar", &g_cheat.esp.showArmor);
					custom::Checkbox("Distance", &g_cheat.esp.showDistance);

					custom::Combo("Box Style", &g_cheat.esp.boxStyle, box_style_list, 2);

					static float boxThick = g_cheat.esp.boxThick;
					if (custom::SliderFloat("Box Thickness", &boxThick, 0.5f, 5.f))
						g_cheat.esp.boxThick = boxThick;

					static float skelThick = g_cheat.esp.skeletonThick;
					if (custom::SliderFloat("Skeleton Thickness", &skelThick, 0.5f, 5.f))
						g_cheat.esp.skeletonThick = skelThick;
				}
				custom::EndChild();

				ImGui::SameLine(0, ImGui::GetStyle().ItemSpacing.x * 3);

				// ---------- Right: colors ----------
				custom::Child("ESP Colors##esp_r", ImVec2(half_w, full_h), true);
				{
					custom::ColorEdit4("Box Color", &g_cheat.esp.boxColor.x, picker_flags);
					custom::ColorEdit4("Skeleton Color", &g_cheat.esp.skeletonColor.x, picker_flags);
					custom::ColorEdit4("Name Color", &g_cheat.esp.nameColor.x, picker_flags);
					custom::ColorEdit4("Tracer Color", &g_cheat.esp.tracerColor.x, picker_flags);
				}
				custom::EndChild();
			}

			// ============================================================
			//  TAB 2: Overlay (FOV + ESP preview note)
			// ============================================================
			if (p_tabs.IsTabActive(2))
			{
				ImGui::SetCursorPos(ImVec2(200.f, 85 + page_offset));
				custom::Child("Overlay Info##ov", ImVec2(ImGui::GetContentRegionAvail().x - 21, 460), true);
				{
					ImGui::PushFont(font::regular_m);
					ImGui::TextColored(ImVec4(1, 1, 1, 1), "Overlay is always active");
					ImGui::PopFont();
					ImGui::Spacing();
					ImGui::PushFont(font::esp_font);
					ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.f),
						"The ESP and FOV circle are drawn\n"
						"directly on the background layer\n"
						"(transparent window on top of FiveM).\n\n"
						"Make sure this window is always\n"
						"on top via the taskbar.");
					ImGui::PopFont();
					ImGui::Spacing();
					custom::Checkbox("Main color", &checkboxes[0]);
					custom::ColorEdit4("Accent color", (float*)&c::main_color, picker_flags);
				}
				custom::EndChild();
			}

			// ============================================================
			//  TAB 3: Misc
			// ============================================================
			if (p_tabs.IsTabActive(3))
			{
				ImGui::SetCursorPos(ImVec2(200.f, 85 + page_offset));
				custom::Child("Misc##misc", ImVec2(ImGui::GetContentRegionAvail().x - 21, 460), true);
				{
					custom::Checkbox("Crosshair", &checkboxes[70]);
					custom::Checkbox("FPS Counter", &checkboxes[71]);
					custom::Checkbox("No Recoil", &checkboxes[72]);
					custom::Checkbox("No Spread", &checkboxes[73]);
					custom::Checkbox("God Mode (local)", &checkboxes[74]);
				}
				custom::EndChild();
			}

			// ============================================================
			//  TAB 4: Config
			// ============================================================
			if (p_tabs.IsTabActive(4))
			{
				ImGui::SetCursorPos(ImVec2(200.f, 85 + page_offset));
				custom::Child("Config##cfg", ImVec2(ImGui::GetContentRegionAvail().x - 21, 460), true);
				{
					custom::Button("Save Config", ImVec2(ImGui::GetContentRegionAvail().x, 50));
					custom::Button("Load Config", ImVec2(ImGui::GetContentRegionAvail().x, 50));
					custom::Button("Reset to Default", ImVec2(ImGui::GetContentRegionAvail().x, 50));
				}
				custom::EndChild();
			}

			// ============================================================
			//  OVERLAY: ESP + FOV drawn on the background draw list
			//  (happens every frame regardless of which tab is active)
			// ============================================================
			{
				ImDrawList* overlayDl = ImGui::GetBackgroundDrawList();
				float scrW = (float)ImGui::GetIO().DisplaySize.x;
				float scrH = (float)ImGui::GetIO().DisplaySize.y;

				// Lock & snapshot player data
				Player  snapPlayers[CheatState::MAX_PLAYERS];
				int     snapCount = 0;
				ViewPort snapVP;
				{
					std::lock_guard<std::mutex> lk(g_cheat.dataMutex);
					snapCount = g_cheat.playerCount;
					memcpy(snapPlayers, g_cheat.players, snapCount * sizeof(Player));
					snapVP = g_cheat.viewPort;
				}

				// Draw FOV circle
				silentaim::DrawFOV(overlayDl, g_cheat.silentAim, scrW, scrH);

				// Draw ESP
				esprenderer::DrawAll(overlayDl, snapPlayers, snapCount, snapVP, scrW, scrH, g_cheat.esp);

				// Run silent aim (writes to game memory)
				silentaim::Update(snapPlayers, snapCount, g_cheat.silentAim, scrW, scrH, snapVP);
			}

					p_notif.Render();
				}
				End();
			} // end if loader_done

			Render();
		const float clear_color_with_alpha[4] = { clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w };
		g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
		g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		g_pSwapChain->Present(1, 0);

	}

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	CleanupDeviceD3D();
	::DestroyWindow(hwnd);
	::UnregisterClassW(wc.lpszClassName, wc.hInstance);

	return 0;
}

bool CreateDeviceD3D(HWND hWnd)
{

	DXGI_SWAP_CHAIN_DESC sd;
	ZeroMemory(&sd, sizeof(sd));
	sd.BufferCount = 2;
	sd.BufferDesc.Width = 0;
	sd.BufferDesc.Height = 0;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferDesc.RefreshRate.Numerator = 60;
	sd.BufferDesc.RefreshRate.Denominator = 1;
	sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.OutputWindow = hWnd;
	sd.SampleDesc.Count = 1;
	sd.SampleDesc.Quality = 0;
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	UINT createDeviceFlags = 0;
	D3D_FEATURE_LEVEL featureLevel;
	const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
	HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
	if (res == DXGI_ERROR_UNSUPPORTED)
		res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
	if (res != S_OK)
		return false;

	CreateRenderTarget();
	return true;
}

void CleanupDeviceD3D()
{
	CleanupRenderTarget();
	if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
	if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
	if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget()
{
	ID3D11Texture2D* pBackBuffer;
	g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
	g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
	pBackBuffer->Release();
}

void CleanupRenderTarget()
{
	if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return true;

	switch (msg)
	{
	case WM_SIZE:
		if (wParam == SIZE_MINIMIZED)
			return 0;
		g_ResizeWidth = (UINT)LOWORD(lParam);
		g_ResizeHeight = (UINT)HIWORD(lParam);
		return 0;
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU)
			return 0;
		break;
	case WM_DESTROY:
		::PostQuitMessage(0);
		return 0;
	}
	return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}