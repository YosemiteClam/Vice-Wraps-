/* Places of the methods in the tables of Direct3D's objects, as the compiler has them. */
#define COBJMACROS
#define CINTERFACE
#pragma warning(disable : 4201) /* the header's own */
#include <d3d12.h>
#include <stddef.h>
#define SLOT(t, m) (offsetof(t##Vtbl, m) / sizeof(void*))
const size_t slot_placed = SLOT(ID3D12Device10, CreatePlacedResource), slot_placed1 = SLOT(ID3D12Device10, CreatePlacedResource1),
    slot_placed2 = SLOT(ID3D12Device10, CreatePlacedResource2), slot_committed = SLOT(ID3D12Device10, CreateCommittedResource),
    slot_execute = SLOT(ID3D12CommandQueue, ExecuteCommandLists);
