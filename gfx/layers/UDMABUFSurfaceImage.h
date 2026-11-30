/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef SURFACE_UDMABUF_H
#define SURFACE_UDMABUF_H

#include "ImageContainer.h"

class UdmabufSurface;

namespace mozilla {
namespace layers {

class TextureClient;

class UdmabufSurfaceImage : public Image {
 public:
  explicit UdmabufSurfaceImage(UdmabufSurface* aSurface);
  ~UdmabufSurfaceImage();

  UdmabufSurface* GetSurface() { return mSurface; }
  gfx::IntSize GetSize() const override;
  already_AddRefed<gfx::SourceSurface> GetAsSourceSurface() override;
  nsresult BuildSurfaceDescriptorBuffer(
      SurfaceDescriptorBuffer& aSdBuffer, BuildSdbFlags aFlags,
      const std::function<MemoryOrShmem(uint32_t)>& aAllocate) override;
  TextureClient* GetTextureClient(KnowsCompositor* aKnowsCompositor) override;

 private:
  RefPtr<UdmabufSurface> mSurface;
  RefPtr<TextureClient> mTextureClient;
};

}  // namespace layers
}  // namespace mozilla

#endif  // SURFACE_UDMABUF_H
