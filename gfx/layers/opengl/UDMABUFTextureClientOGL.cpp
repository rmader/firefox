/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "UDMABUFTextureClientOGL.h"

#include "gfxPlatform.h"
#include "mozilla/widget/UdmabufSurface.h"

namespace mozilla::layers {

using namespace gfx;

UDMABUFTextureData::UDMABUFTextureData(UdmabufSurface* aSurface,
                                     BackendType aBackend)
    : mSurface(aSurface), mBackend(aBackend) {
  MOZ_ASSERT(mSurface);
}

UDMABUFTextureData::~UDMABUFTextureData() = default;

bool UDMABUFTextureData::Serialize(SurfaceDescriptor& aOutDescriptor) {
  return mSurface->Serialize(aOutDescriptor);
}

void UDMABUFTextureData::FillInfo(TextureData::Info& aInfo) const {
  aInfo.size = gfx::IntSize(mSurface->GetWidth(), mSurface->GetHeight());
  aInfo.format = mSurface->GetFormat();
  aInfo.hasSynchronization = false;
  aInfo.supportsMoz2D = false;
  aInfo.canExposeMappedData = false;
}

bool UDMABUFTextureData::Lock(OpenMode) {
  MOZ_DIAGNOSTIC_CRASH("Not implemented.");
  return false;
}

void UDMABUFTextureData::Unlock() { MOZ_DIAGNOSTIC_CRASH("Not implemented."); }

already_AddRefed<DataSourceSurface> UDMABUFTextureData::GetAsSurface() {
  // TODO: Update for debug purposes.
  return nullptr;
}

void UDMABUFTextureData::Deallocate(LayersIPCChannel*) { mSurface = nullptr; }

void UDMABUFTextureData::Forget(LayersIPCChannel*) { mSurface = nullptr; }

}  // namespace mozilla::layers
