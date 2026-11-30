/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef MOZILLA_GFX_UDMABUFTEXTURECLIENTOGL_H
#define MOZILLA_GFX_UDMABUFTEXTURECLIENTOGL_H

#include "mozilla/layers/TextureClientOGL.h"

class UdmabufSurface;

namespace mozilla {
namespace layers {

class UDMABUFTextureData : public TextureData {
 public:
  static UDMABUFTextureData* Create(UdmabufSurface* aSurface,
                                   gfx::BackendType aBackend) {
    return new UDMABUFTextureData(aSurface, aBackend);
  }

  ~UDMABUFTextureData();

  TextureType GetTextureType() const override { return TextureType::DMABUF; }

  void FillInfo(TextureData::Info& aInfo) const override;

  bool Lock(OpenMode) override;

  void Unlock() override;

  bool Serialize(SurfaceDescriptor& aOutDescriptor) override;

  RemoteDecoderVideoType GetRemoteDecoderVideoType() override {
    return RemoteDecoderVideoType::DMABuf;
  }

  void Deallocate(LayersIPCChannel*) override;

  void Forget(LayersIPCChannel*) override;

  // For debugging purposes only.
  already_AddRefed<gfx::DataSourceSurface> GetAsSurface();

 protected:
  UDMABUFTextureData(UdmabufSurface* aSurface, gfx::BackendType aBackend);

  RefPtr<UdmabufSurface> mSurface;
  gfx::BackendType mBackend;
};

}  // namespace layers
}  // namespace mozilla

#endif  // MOZILLA_GFX_UDMABUFTEXTURECLIENTOGL_H
