#include <iostream>
#include <sstream>

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

using namespace std;

int
main(int, char**)
{
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO))
    {
        cerr << "SDL_Init failed: " << SDL_GetError() << endl;
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_GPUDevice* gpuDevice = nullptr;
    int status = 0;

    try
    {
        window = SDL_CreateWindow("GamePot", 1024, 768, SDL_WINDOW_RESIZABLE);
        if (!window)
        {
            ostringstream os;
            os << "SDL_CreateWindow failed: " << SDL_GetError() << endl;
            throw std::runtime_error(os.str());
        }

        renderer = SDL_CreateRenderer(window, nullptr);
        if (!renderer)
        {
            ostringstream os;
            os << "SDL_CreateRenderer failed: " << SDL_GetError() << endl;
            throw std::runtime_error(os.str());
        }

        if (!SDL_SetRenderVSync(renderer, 1))
        {
            ostringstream os;
            os << "SDL_SetRenderVSync failed: " << SDL_GetError() << endl;
            throw std::runtime_error(os.str());
        }

        gpuDevice = SDL_CreateGPUDevice(
            SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
            true,
            NULL);

        if (gpuDevice == nullptr)
        {
            ostringstream os;
            os << "SDL_CreateGPUDevice failed: " << SDL_GetError() << endl;
            throw std::runtime_error(os.str());
        }

        if (!SDL_ClaimWindowForGPUDevice(gpuDevice, window))
        {
            ostringstream os;
            os << "SDL_ClaimWindowForGPUDevice failed: " << SDL_GetError() << endl;
            throw std::runtime_error(os.str());
        }

        cerr << "Initialization successful." << endl;
    }
    catch (const std::exception& ex)
    {
        cerr << ex.what() << endl;
        status = 1;
    }

    if (renderer)
    {
        SDL_DestroyRenderer(renderer);
    }

    if (window)
    {
        SDL_ReleaseWindowFromGPUDevice(gpuDevice, window);
        SDL_DestroyWindow(window);
    }

    if (gpuDevice)
    {
        SDL_DestroyGPUDevice(gpuDevice);
    }

    SDL_Quit();

    return status;
}
