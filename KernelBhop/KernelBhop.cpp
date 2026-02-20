#include <iostream>

#include "KeInterface.h"
#include "Types.h"
#include <Windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")

void GetDesktopResolution(int& horizontal, int& vertical)
{
	RECT desktop;
	const HWND hDesktop = GetDesktopWindow();
	GetWindowRect(hDesktop, &desktop);
	horizontal = desktop.right;
	vertical = desktop.bottom;
}

namespace rage
{
	template <typename T>
	union matrix44
	{
		T data[4][4];
		struct
		{
			struct
			{
				T x, y, z, w;
			} rows[4];
		};
	};

	typedef matrix44<float> fmatrix44;
}

using namespace rage;

struct grcViewport
{
	fmatrix44 m_world;
	fmatrix44 m_worldView;
	fmatrix44 m_worldViewProj;
	fmatrix44 m_inverseView;
	fmatrix44 m_view;
	fmatrix44 m_projection;
};

struct CViewportGame
{
private:
	char m_pad[8];

public:
	grcViewport viewport;
};

void Print(float v[4][4]) {
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			std::cout << "m" << j * i << " " << v[i][j] << " ";
		}
		std::cout << std::endl;
	}
}

Vector2 WS2(Vector3 world_pos, D3DXMATRIX matrix) {
	D3DXMATRIX viewmatrix;
	D3DXMatrixTranspose(&viewmatrix, &matrix);
	auto vec_x = D3DXVECTOR4(viewmatrix._21, viewmatrix._22, viewmatrix._23, viewmatrix._24),
		vec_y = D3DXVECTOR4(viewmatrix._31, viewmatrix._32, viewmatrix._33, viewmatrix._34),
		vec_z = D3DXVECTOR4(viewmatrix._41, viewmatrix._42, viewmatrix._43, viewmatrix._44);
	 
	auto screen_pos = D3DXVECTOR3((vec_x.x * world_pos.x) + (vec_x.y * world_pos.y) + (vec_x.z * world_pos.z) + vec_x.w,
		(vec_y.x * world_pos.x) + (vec_y.y * world_pos.y) + (vec_y.z * world_pos.z) + vec_y.w,
		(vec_z.x * world_pos.x) + (vec_z.y * world_pos.y) + (vec_z.z * world_pos.z) + vec_z.w);

	if (screen_pos.z <= 0.1f)
		return Vector2(0, 0);

	screen_pos.z = 1.0f / screen_pos.z;
	screen_pos.x *= screen_pos.z;
	screen_pos.y *= screen_pos.z;

	int screen_width = 0;
	int screen_height = 0;
	GetDesktopResolution(screen_width, screen_height);

	auto width = screen_width;
	auto height = screen_height;
	float x_temp = width / 2;
	float y_temp = height / 2;

	screen_pos.x += x_temp + float(0.5f * screen_pos.x * width + 0.5f);
	screen_pos.y = y_temp - float(0.5f * screen_pos.y * height + 0.5f);
	return Vector2(screen_pos.x, screen_pos.y);
}


int main()
{
	KeInterface Driver("\\\\.\\kernelhop");

	// Get address of client.dll & pid of csgo from our driver
	uint64_t ProcessId = Driver.GetTargetPid();
	uintptr_t ClientAddress = Driver.GetClientModule();
	uint64_t Version = Driver.GetVersion();

	std::cout << "Found fivem Process Id: " << ProcessId << std::endl;
	std::cout << "Found fivem version: " << Version << std::endl;
	std::cout << "Found .exe ClientBase: " << ClientAddress << std::endl;

	uintptr_t FivemPTR = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, ClientAddress, sizeof(ULONG64));
	uintptr_t WorldPTR = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, (ClientAddress + 0x26684d8), sizeof(ULONG64));
	uintptr_t LocalPED = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, (WorldPTR + 0x8), sizeof(ULONG64));
	uintptr_t ReplayInterface = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, ClientAddress + 0x20304c8, sizeof(ULONG64));
	uintptr_t PedInterface = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, ReplayInterface + 0x18, sizeof(ULONG64));
	uintptr_t PedList = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, PedInterface + 0x100, sizeof(ULONG64));
	int32_t CurrentPeds = Driver.ReadVirtualMemory<int32_t>(ProcessId, PedInterface + 0x108, sizeof(ULONG64));
	uintptr_t MaxPeds = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, PedInterface + 0x110, sizeof(ULONG64));

	uintptr_t ViewPortPtr = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, ClientAddress + 0x20d8c90, sizeof(ULONG64));

	int i = 0;
	while (true)
	{
		if (!WorldPTR || !ReplayInterface)
		{
			std::cout << "Off server" << std::endl;
			continue;
		}
		uintptr_t CurrentPed = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, PedList + (i * 0x10), sizeof(ULONG64));
		if (LocalPED == CurrentPed) {
			std::cout << ClientAddress + 0x20d8c90 << std::endl;
			std::cout << ViewPortPtr << std::endl;
			//grcViewport ViewPortArr = {};
			//CViewportGame ViewPorStruct = {};

			float ViewPortArr[4][4];
			float ViewPortArr2[16];

			//std::memcpy(&ViewPortArr, &ViewPortPtr, sizeof(ViewPortPtr));
			//std::memcpy(&ViewPorStruct, &ViewPortPtr, sizeof(ViewPortPtr));

			for (int ii = 0; ii < 16; ii++) {
				uintptr_t c = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, ViewPortPtr + 0x24C + (ii * sizeof(float)), sizeof(ULONG64));
				float cc = 0;
				std::memcpy(&cc, &c, sizeof(c));
				ViewPortArr2[ii] = cc;
			}

			ViewPortArr[0][0] = ViewPortArr2[0];
			ViewPortArr[0][1] = ViewPortArr2[1];
			ViewPortArr[0][2] = ViewPortArr2[2];
			ViewPortArr[0][3] = ViewPortArr2[3];

			ViewPortArr[1][0] = ViewPortArr2[4];
			ViewPortArr[1][1] = ViewPortArr2[5];
			ViewPortArr[1][2] = ViewPortArr2[6];
			ViewPortArr[1][3] = ViewPortArr2[7];

			ViewPortArr[2][0] = ViewPortArr2[8];
			ViewPortArr[2][1] = ViewPortArr2[9];
			ViewPortArr[2][2] = ViewPortArr2[10];
			ViewPortArr[2][3] = ViewPortArr2[11];

			ViewPortArr[3][0] = ViewPortArr2[12];
			ViewPortArr[3][1] = ViewPortArr2[13];
			ViewPortArr[3][2] = ViewPortArr2[14];
			ViewPortArr[3][3] = ViewPortArr2[15];

			D3DXMATRIX ViewPortArr3 = D3DXMATRIX(
				ViewPortArr[0][0], ViewPortArr[1][0], ViewPortArr[2][0], ViewPortArr[3][0],
				ViewPortArr[0][1], ViewPortArr[1][1], ViewPortArr[2][1], ViewPortArr[3][1],
				ViewPortArr[0][2], ViewPortArr[1][2], ViewPortArr[2][2], ViewPortArr[3][2],
				ViewPortArr[0][3], ViewPortArr[1][3], ViewPortArr[2][3], ViewPortArr[3][3]
			);

			uintptr_t PedHelthPtr = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, CurrentPed + 0x280, sizeof(ULONG64));
			uintptr_t PedNavigationPtr = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, CurrentPed + 0x30, sizeof(ULONG64));
			uintptr_t PedCoordsPtrx = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, (PedNavigationPtr + 0x50) + 0x0, sizeof(ULONG64));
			uintptr_t PedCoordsPtry = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, (PedNavigationPtr + 0x50) + 0x4, sizeof(ULONG64));
			uintptr_t PedCoordsPtrz = Driver.ReadVirtualMemory<uintptr_t>(ProcessId, (PedNavigationPtr + 0x50) + 0x8, sizeof(ULONG64));

			float PedHelth, PedCoordsPtrxf, PedCoordsPtryf, PedCoordsPtrzf;
			std::memcpy(&PedCoordsPtrxf, &PedCoordsPtrx, sizeof(PedCoordsPtrx));
			std::memcpy(&PedCoordsPtryf, &PedCoordsPtry, sizeof(PedCoordsPtry));
			std::memcpy(&PedCoordsPtrzf, &PedCoordsPtrz, sizeof(PedCoordsPtrz));
			Vector3 PedCoords = { PedCoordsPtrxf,PedCoordsPtryf,PedCoordsPtrzf };

			std::memcpy(&PedHelth, &PedHelthPtr, sizeof(PedHelthPtr));
			//std::memcpy(&PedCoords, &PedCoordsPtr, sizeof(PedCoordsPtr));
			
			//std::cout << PedCoordsPtr << std::endl;

			Vector2 sc = WS2(PedCoords, ViewPortArr3);

			std::cout << sc.x << " y " << sc.y << std::endl;

			std::cout << "Ped > " << i << " x " << PedCoords.x << " y " << PedCoords.y << " z " << PedCoords.z << std::endl;
		}
		else {
			//std::cout << "Skipping self" << std::endl;
		}
		i++;
		Sleep(100);
		if (i >= MaxPeds) i = 0;
	}


	/*while (true)
	{
		// Constantly check if player is in ground
		DWORD InGround = Driver.ReadVirtualMemory<DWORD>(ProcessId, LocalPlayer + FFLAGS, sizeof(ULONG));
		// Check if space is down & player is in ground
		if ((GetAsyncKeyState(VK_SPACE) & 0x8000) && (InGround & 1 == 1))
		{
			// Jump
			Driver.WriteVirtualMemory(ProcessId, ClientAddress + FORCE_JUMP, 0x5, 8);
			Sleep(50);
			// Restore
			Driver.WriteVirtualMemory(ProcessId, ClientAddress + FORCE_JUMP, 0x4, 8);
			
		}
		Sleep(10);
	}*/
    return 0;
}

