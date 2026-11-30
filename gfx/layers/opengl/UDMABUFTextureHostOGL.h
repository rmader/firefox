/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef MOZILLA_GFX_UDMABUFTEXTUREHOSTOGL_H
#define MOZILLA_GFX_UDMABUFTEXTUREHOSTOGL_H

#include "mozilla/gfx/2D.h"
#include "mozilla/layers/CompositorOGL.h"
#include "mozilla/layers/TextureHostOGL.h"

class UdmabufSurface;

namespace mozilla {
namespace layers {

/**
 * A TextureHost for shared class UdmabufSurface;
 */
class UDMABUFTextureHostOGL : public TextureHost {
 public:
  UDMABUFTextureHostOGL(TextureFlags aFlags,
                       const SurfaceDescriptorDMABuf& aDesc);
  virtual ~UDMABUFTextureHostOGL();

  bool IsValid() override { return !!mSurface; }

  gfx::SurfaceFormat GetFormat() const override;
  already_AddRefed<gfx::DataSourceSurface> GetAsSurface(
      gfx::DataSourceSurface* aSurface) override;

  gl::GLContext* gl() const;

  gfx::IntSize GetSize() const override;

#ifdef MOZ_LAYERS_HAVE_LOG
  const char* Name() override { return "UDMABUFTextureHostOGL"; }
#endif
  uint32_t NumSubTextures() override;

  gfx::YUVColorSpace GetYUVColorSpace() const override;
  gfx::ColorRange GetColorRange() const override;
  gfx::TransferFunction GetTransferFunction() const override;

  void CreateRenderTexture(
      const wr::ExternalImageId& aExternalImageId) override;

  void PushResourceUpdates(wr::TransactionBuilder& aResources,
                           ResourceUpdateOp aOp,
                           const Range<wr::ImageKey>& aImageKeys,
                           const wr::ExternalImageId& aExtID) override;

  void PushDisplayItems(wr::DisplayListBuilder& aBuilder,
                        const wr::LayoutRect& aBounds,
                        const wr::LayoutRect& aClip, wr::ImageRendering aFilter,
                        const Range<wr::ImageKey>& aImageKeys,
                        PushDisplayItemFlagSet aFlags) override;

  SurfaceDescriptor GetSurfaceDescriptor() override;

 protected:
  const SurfaceDescriptorDMABuf mDescriptor;
  RefPtr<GLTextureSource> mTextureSource;
  RefPtr<UdmabufSurface> mSurface;
};

}  // namespace layers
}  // namespace mozilla

#endif  // MOZILLA_GFX_UDMABUFTEXTUREHOSTOGL_H
