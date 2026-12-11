// Source exposure: mixed (community declarations and implementation source; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers; spinlock helpers adapted from the cited community source; BSTArray container layout follows the in-tree ShadowSceneNode.h pattern.
// Adapted bodies: BSSpinLock::Lock, BSSpinLock::Unlock (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSAtomic.cpp, MIT); AutoMemContext follows the in-tree AutoMemContext.h pattern.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGraphics, Renderer, MenuManagerDrawInterfaceStartHook, UpdateViewPort, UpdateRenderTargetsAndStates, SetPerFrameBuffers, SetRenderTarget, SetDepthStencilRenderTarget, GetDepthStencilTarget_MAIN, GetImageSpaceRenderTarget_TAAMASK_SSRMASK_SWAP, DrainRenderPassDeferredFreeQueue, BSBatchRenderer, ClearAlphaGeometryGroups, AutoMemContext: CRASHLOGGER_PDB(59818@2026.10.24)
// UI, menuStack, menuSystemVisible, UI_MENU_FLAGS, kTopmostRenderedMenu, IMenu, menuFlags, Accept, PostCreate, Unk_03, ProcessMessage, AdvanceMovie, PostDisplay, TopmostRenderedMenu, GPtr, BSTArray, BSTArrayBase, BSTArrayHeapAllocator, capacity, size, iterator, begin, end, empty, BSScaleformManager, BSScaleformRenderer, renderer, BSSpinLock, Lock, Unlock, ImageSpaceManager, RenderTargetManager, State, screenWidth, screenHeight: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererShadowState, stateUpdateFlags: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// BSAutoLock, SpinBackoff, Pause, spins, GetCurrentRenderTarget, BeginDisplay, EndDisplay, ApplyEffect, SetAlphaBlendModeExtra, blendModeExtra, g_memoryContext_tls_0x768, g_displayGamma, g_savedDepthStencilTarget, g_shadowState, g_renderer, g_renderTargetManager, g_graphicsState, g_scaleformManager, g_renderLock, g_imageSpaceManager, savedContext, owningThread, lockCount, lock, object, BSTArrayIterator, QBuffer, buffer, last, current, unknown00, unknown04, unknown08, unknown128: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long a_milliseconds);

extern __declspec(thread) std::uint32_t g_memoryContext_tls_0x768;

// Scoped guard that installs a thread-local allocation context and restores the previous one on exit.
class AutoMemContext
{
public:
    // Save the current thread allocation context and install the requested one.
    explicit AutoMemContext(std::uint32_t a_context) : savedContext(0)
    {
        savedContext = g_memoryContext_tls_0x768;
        g_memoryContext_tls_0x768 = a_context;
    }

    // Restore the saved thread allocation context.
    ~AutoMemContext()
    {
        g_memoryContext_tls_0x768 = savedContext;
    }

private:
    std::uint32_t savedContext;  // 00
};
static_assert(sizeof(AutoMemContext) == 0x4, "AutoMemContext size");

// Yielding backoff counter used while waiting for a contended spinlock.
class SpinBackoff
{
public:
    // Initialize the spin counter to zero.
    SpinBackoff() : spins(0) {}

    // Yield briefly for the fast-spin threshold, then sleep for one millisecond.
    void Pause()
    {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

private:
    std::uint32_t spins;  // 00
};

// Re-entrant spinlock storing the owning thread identifier and recursion depth.
class BSSpinLock
{
public:
    // Acquire the spinlock, spinning with backoff when contended.
    void Lock(std::uint32_t a_pauseAttempts = 0)
    {
        const unsigned long threadId = GetCurrentThreadId();
        // Order reading the owner after obtaining the caller thread id.
        _mm_lfence();
        if (owningThread == threadId) {
            // volatile: atomic spinlock recursion counter accessed via interlocked intrinsic
            _InterlockedIncrement(reinterpret_cast<volatile long*>(&lockCount));
        } else {
            std::uint32_t attempts = 0;
            SpinBackoff backoff;
            // volatile: atomic spinlock count accessed via interlocked compare-exchange
            bool acquired = (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 1, 0) == 0);
            if (!acquired) {
                do {
                    ++attempts;
                    // Back off briefly before re-testing the lock count.
                    _mm_pause();
                    // volatile: atomic spinlock count retry via interlocked compare-exchange
                    acquired = (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 1, 0) == 0);
                } while (!acquired && attempts < a_pauseAttempts);
                while (!acquired) {
                    backoff.Pause();
                    // volatile: atomic spinlock count retry after thread yield
                    acquired = (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 1, 0) == 0);
                }
                // Order subsequent reads after contended lock acquisition.
                _mm_lfence();
            }
            owningThread = threadId;
            // Publish the owning thread before entering the critical section.
            _mm_sfence();
        }
    }

    // Release one level of ownership if held by the calling thread.
    void Unlock()
    {
        // Serialize earlier loads before reading the lock owner.
        _mm_lfence();
        if (owningThread == GetCurrentThreadId()) {
            if (lockCount == 1) {
                owningThread = 0;
                // Publish the cleared owner before releasing the final hold count.
                _mm_mfence();
                // volatile: atomic spinlock release via interlocked compare-exchange
                _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 0, 1);
            } else {
                // volatile: atomic nested spinlock release via interlocked decrement
                _InterlockedDecrement(reinterpret_cast<volatile long*>(&lockCount));
            }
        }
    }

    std::uint32_t owningThread;  // 00
    std::uint32_t lockCount;     // 04
};
static_assert(sizeof(BSSpinLock) == 0x8, "BSSpinLock size");

// Scoped RAII lock guard for a BSSpinLock.
class BSAutoLock
{
public:
    // Acquire the target spinlock on entry.
    explicit BSAutoLock(BSSpinLock& a_lock) : lock(&a_lock)
    {
        lock->Lock();
    }

    // Release the target spinlock on scope exit.
    ~BSAutoLock()
    {
        lock->Unlock();
    }

private:
    BSSpinLock* lock;  // 00
};
static_assert(sizeof(BSAutoLock) == 0x8, "BSAutoLock size");

// Minimal intrusive smart-pointer wrapper used by Scaleform menu entries.
template <class T>
class GPtr
{
public:
    // Dereference the underlying object pointer.
    T* operator->() const { return object; }

    // Check whether the pointer is non-null.
    explicit operator bool() const { return object != nullptr; }

    T* object;  // 00
};

// Interface menu behavior bitflags.
enum class UI_MENU_FLAGS : std::uint32_t
{
    kTopmostRenderedMenu = 1u << 9,
};

// Minimal interface menu prefix exposing flags and virtual PostDisplay at slot 6.
class IMenu
{
public:
    virtual ~IMenu();                                                      // 00
    virtual void          Accept(void* a_processor);                       // 01
    virtual void          PostCreate();                                    // 02
    virtual void          Unk_03();                                        // 03
    virtual std::uint32_t ProcessMessage(void* a_message);                 // 04
    virtual void          AdvanceMovie(float a_interval, std::uint32_t a_currentTime);  // 05
    virtual void          PostDisplay();                                   // 06

    // Return whether this menu marks the topmost rendered menu boundary.
    bool TopmostRenderedMenu() const
    {
        return (menuFlags & static_cast<std::uint32_t>(UI_MENU_FLAGS::kTopmostRenderedMenu)) > 0;
    }

    std::uint8_t  unknown08[0x14];  // 08
    std::uint32_t menuFlags;        // 1C
};
static_assert(offsetof(IMenu, menuFlags) == 0x1C, "IMenu::menuFlags offset");

// Base storing the active element count for BSTArray containers.
class BSTArrayBase
{
public:
    // Return whether the array contains no elements.
    bool empty() const { return size == 0; }

    std::uint32_t size;  // 00
};

// Heap allocator base storing the element buffer and capacity for BSTArray containers.
class BSTArrayHeapAllocator
{
public:
    // Return the raw element storage pointer.
    void* QBuffer() { return buffer; }

    void*         buffer;    // 00
    std::uint32_t capacity;  // 08
};

// Iterator over contiguous BSTArray elements with user-defined copy constructor and destructor.
template <class T>
class BSTArrayIterator
{
public:
    // Initialize the cursor from an element pointer.
    explicit BSTArrayIterator(T* a_ptr) : current(a_ptr) {}

    // Copy an existing iterator cursor.
    BSTArrayIterator(const BSTArrayIterator& a_other) : current(a_other.current) {}

    // Empty user-defined destructor matching the container's iterator lifetime tracking.
    ~BSTArrayIterator() {}

    // Compare two iterators for inequality.
    bool operator!=(const BSTArrayIterator& a_other) const { return current != a_other.current; }

    // Dereference the pointed-to element.
    T& operator*() const { return *current; }

    // Advance to the next element.
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }

    // Step back to the previous element.
    BSTArrayIterator& operator--()
    {
        --current;
        return *this;
    }

    T* current;  // 00
};

// Contiguous array container matching the heap-allocator and size-base layout.
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    using iterator = BSTArrayIterator<T>;

    // Return an iterator to the first element, or null when empty.
    iterator begin()
    {
        if (!this->size) {
            return iterator(nullptr);
        }
        return iterator(static_cast<T*>(A::QBuffer()));
    }

    // Return an iterator to the last element, or null when empty.
    iterator last()
    {
        if (!this->size) {
            return iterator(nullptr);
        }
        return iterator(static_cast<T*>(A::QBuffer()) + (this->size - 1));
    }

    // Return a past-the-end iterator, or null when empty.
    iterator end()
    {
        if (!this->size) {
            return iterator(nullptr);
        }
        return iterator(static_cast<T*>(A::QBuffer()) + this->size);
    }
};
static_assert(offsetof(BSTArray<GPtr<IMenu>>, size) == 0x10, "BSTArray::size offset");

// Minimal UI / MenuManager layout exposing the open menu stack and visibility flag.
class UI
{
public:
    std::uint8_t          unknown00[0x110];   // 000
    BSTArray<GPtr<IMenu>> menuStack;          // 110
    std::uint8_t          unknown128[0x98];   // 128
    bool                  menuSystemVisible;  // 1C0
};
static_assert(offsetof(UI, menuStack) == 0x110, "UI::menuStack offset");
static_assert(offsetof(UI, menuSystemVisible) == 0x1C0, "UI::menuSystemVisible offset");

// Scaleform renderer wrapper owning begin/end display hooks.
struct BSScaleformRenderer
{
    void BeginDisplay();
    void EndDisplay();
};

// Minimal Scaleform manager layout exposing the renderer pointer.
class BSScaleformManager
{
public:
    std::uint8_t              unknown00[0x10];  // 00
    GPtr<BSScaleformRenderer> renderer;         // 10
};
static_assert(offsetof(BSScaleformManager, renderer) == 0x10, "BSScaleformManager::renderer offset");

// Image-space post-processing manager.
class ImageSpaceManager
{
public:
    void ApplyEffect(std::uint32_t a_effect, std::int32_t a_sourceTarget, std::int32_t a_destTarget, void* a_param);
};

// Batch renderer static helper declarations.
class BSBatchRenderer
{
public:
    static void ClearAlphaGeometryGroups();
};

std::int32_t GetImageSpaceRenderTarget_TAAMASK_SSRMASK_SWAP();
void DrainRenderPassDeferredFreeQueue();

namespace BSGraphics
{
    // Shadow copy of active GPU state and dirty update flags.
    struct RendererShadowState
    {
        std::uint32_t stateUpdateFlags;  // 00
        std::uint8_t  unknown04[0xAC];   // 04
        std::uint32_t blendModeExtra;    // B0

        // Update the extra alpha-blend mode and mark blend state dirty when changed.
        void SetAlphaBlendModeExtra(std::uint32_t a_mode)
        {
            if (blendModeExtra != a_mode) {
                blendModeExtra = a_mode;
                stateUpdateFlags |= 0x80u;
            }
        }
    };
    static_assert(offsetof(RendererShadowState, blendModeExtra) == 0xB0, "RendererShadowState::blendModeExtra offset");

    // Graphics state singleton exposing the active screen dimensions.
    struct State
    {
        std::uint8_t  unknown00[0x24];  // 00
        std::uint32_t screenWidth;      // 24
        std::uint32_t screenHeight;     // 28
    };
    static_assert(offsetof(State, screenWidth) == 0x24, "State::screenWidth offset");
    static_assert(offsetof(State, screenHeight) == 0x28, "State::screenHeight offset");

    // Render target manager handling color and depth-stencil target bindings.
    class RenderTargetManager
    {
    public:
        std::int32_t GetCurrentRenderTarget();
        void         SetRenderTarget(std::uint32_t a_slot, std::int32_t a_target, std::uint32_t a_mode, bool a_updateViewport);
        void         SetDepthStencilRenderTarget(std::int32_t a_target, std::uint32_t a_mode, std::uint32_t a_slice, bool a_updateViewport);
        std::int32_t GetDepthStencilTarget_MAIN();
    };

    // Main graphics renderer interface.
    class Renderer
    {
    public:
        void UpdateViewPort(std::uint32_t a_width, std::uint32_t a_height, bool a_fullResolution);
        void UpdateRenderTargetsAndStates(bool a_clear);
        void SetPerFrameBuffers();

        static void MenuManagerDrawInterfaceStartHook(UI* a_menuManager);  // compared: 0x116ac80
    };

    extern RendererShadowState g_shadowState;
    extern Renderer            g_renderer;
    extern RenderTargetManager g_renderTargetManager;
    extern State               g_graphicsState;
}

extern float               g_displayGamma;
extern std::int32_t        g_savedDepthStencilTarget;
extern BSScaleformManager* g_scaleformManager;
extern BSSpinLock          g_renderLock;
extern ImageSpaceManager*  g_imageSpaceManager;
