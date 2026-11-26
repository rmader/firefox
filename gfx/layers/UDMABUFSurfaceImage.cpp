/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "UDMABUFSurfaceImage.h"

#include "GLBlitHelper.h"
#include "GLContext.h"
#include "GLContextEGL.h"
#include "GLContextProvider.h"
#include "GLContextTypes.h"  // for GLContext, etc
#include "GLReadTexImageHelper.h"
#include "ScopedGLHelpers.h"
#include "mozilla/StaticMutex.h"
#include "mozilla/layers/CompositableClient.h"
#include "mozilla/layers/CompositableForwarder.h"
#include "mozilla/layers/UDMABUFTextureClientOGL.h"
#include "mozilla/layers/TextureForwarder.h"
#include "mozilla/widget/UdmabufSurface.h"

using namespace mozilla;
using namespace mozilla::layers;
using namespace mozilla::gfx;
using namespace mozilla::gl;

#ifdef MOZ_LOGGING
#  undef DMABUF_LOG
extern mozilla::LazyLogModule gDmabufLog;
#  define DMABUF_LOG(str, ...) \
    MOZ_LOG(gDmabufLog, mozilla::LogLevel::Debug, (str, ##__VA_ARGS__))
#else
#  define DMABUF_LOG(args)
#endif /* MOZ_LOGGING */

UdmabufSurfaceImage::UdmabufSurfaceImage(UdmabufSurface* aSurface)
    : Image(nullptr, ImageFormat::DMABUF), mSurface(aSurface) {
  DMABUF_LOG("UdmabufSurfaceImage::UdmabufSurfaceImage (%p) aSurface %p UID %d\n",
             this, aSurface, aSurface->GetUID());
  mSurface->GlobalRefAdd();
}

UdmabufSurfaceImage::~UdmabufSurfaceImage() {
  DMABUF_LOG(
      "UdmabufSurfaceImage::~UdmabufSurfaceImage (%p) mSurface %p UID %d\n", this,
      (void*)mSurface.get(), mSurface->GetUID());
  mSurface->GlobalRefRelease();
}

already_AddRefed<gfx::SourceSurface> UdmabufSurfaceImage::GetAsSourceSurface() {
  return mSurface->GetAsSourceSurface();
}

nsresult UdmabufSurfaceImage::BuildSurfaceDescriptorBuffer(
    SurfaceDescriptorBuffer& aSdBuffer, BuildSdbFlags aFlags,
    const std::function<MemoryOrShmem(uint32_t)>& aAllocate) {
  nsresult rv =
      mSurface->BuildSurfaceDescriptorBuffer(aSdBuffer, aFlags, aAllocate);
  if (rv != NS_ERROR_NOT_IMPLEMENTED) {
    // TODO(aosmond): Add support for the RGBA case.
    return rv;
  }

  return Image::BuildSurfaceDescriptorBuffer(aSdBuffer, aFlags, aAllocate);
}

TextureClient* UdmabufSurfaceImage::GetTextureClient(
    KnowsCompositor* aKnowsCompositor) {
  if (!mTextureClient) {
    BackendType backend = BackendType::NONE;
    mTextureClient = TextureClient::CreateWithData(
        UDMABUFTextureData::Create(mSurface, backend), TextureFlags::DEFAULT,
        aKnowsCompositor->GetTextureForwarder().get());
  }
  return mTextureClient;
}

gfx::IntSize UdmabufSurfaceImage::GetSize() const {
  return gfx::IntSize::Truncate(mSurface->GetWidth(), mSurface->GetHeight());
}
