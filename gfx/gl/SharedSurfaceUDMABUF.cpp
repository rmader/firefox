/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "SharedSurfaceUDMABUF.h"

#include "GLContextEGL.h"
#include "MozFramebuffer.h"
#include "gfxPlatform.h"
#include "mozilla/gfx/gfxVars.h"
#include "mozilla/layers/LayersSurfaces.h"  // for SurfaceDescriptor, etc
#include "mozilla/widget/DMABufDevice.h"

namespace mozilla::gl {

/*static*/
UniquePtr<SharedSurface_UDMABUF> SharedSurface_UDMABUF::Create(
    const SharedSurfaceDesc& desc) {
  RefPtr<UdmabufSurface> surface;
  UniquePtr<MozFramebuffer> fb;

  surface = UdmabufSurfaceRGBA::CreateUdmabufSurface(desc.size.width,
                                                     desc.size.height,
                                                     new widget::DRMFormat(GBM_FORMAT_ARGB8888));
  if (!surface || !surface->CreateTextures(desc.gl)) {
    return nullptr;
  }
  surface->SetColorPrimaries(desc.colorSpace);
  surface->SetTransferFunction(desc.transferFunction);
  const auto tex = surface->GetTexture();
  fb = MozFramebuffer::CreateForBacking(desc.gl, desc.size, 0, false, false,
                                        LOCAL_GL_TEXTURE_2D, tex);
  if (!fb) return nullptr;

  return AsUnique(new SharedSurface_UDMABUF(desc, std::move(fb), surface));
}

SharedSurface_UDMABUF::SharedSurface_UDMABUF(const SharedSurfaceDesc& desc,
                                           UniquePtr<MozFramebuffer> fb,
                                           const RefPtr<UdmabufSurface> surface)
    : SharedSurface(desc, std::move(fb)), mSurface(surface) {}

SharedSurface_UDMABUF::~SharedSurface_UDMABUF() {
  const auto& gl = mDesc.gl;
  if (!gl || !gl->MakeCurrent()) {
    return;
  }
  mSurface->ReleaseTextures();
}

void SharedSurface_UDMABUF::ProducerReleaseImpl() { mSurface->FenceSet(); }

void SharedSurface_UDMABUF::WaitForBufferOwnership() { mSurface->FenceWait(); }

Maybe<layers::SurfaceDescriptor> SharedSurface_UDMABUF::ToSurfaceDescriptor() {
  layers::SurfaceDescriptor desc;
  if (!mSurface->Serialize(desc)) return {};
  return Some(desc);
}

/*static*/
UniquePtr<SurfaceFactory_UDMABUF> SurfaceFactory_UDMABUF::Create(GLContext& gl) {
  if (!widget::DMABufDevice::IsDMABufWebGLEnabled()) {
    return nullptr;
  }

  auto dmabufFactory = std::make_unique<SurfaceFactory_UDMABUF>(gl);
  if (dmabufFactory->CanCreateSurface(gl)) {
    return dmabufFactory;
  }

  LOGDMABUF(
      ("SurfaceFactory_UDMABUF::Create() failed, fallback to SW buffers.\n"));
  widget::DMABufDevice::DisableDMABufWebGL();
  return nullptr;
}

bool SurfaceFactory_UDMABUF::CanCreateSurface(GLContext& gl) {
  UniquePtr<SharedSurface> test =
      CreateShared(gfx::IntSize(1, 1), gfx::ColorSpace2::SRGB);
  if (!test) {
    LOGDMABUF((
        "SurfaceFactory_UDMABUF::CanCreateSurface() failed to create surface."));
    return false;
  }
  auto desc = test->ToSurfaceDescriptor();
  if (!desc) {
    LOGDMABUF(
        ("SurfaceFactory_UDMABUF::CanCreateSurface() failed to serialize "
         "surface."));
    return false;
  }
  RefPtr<UdmabufSurface> importedSurface =
      UdmabufSurface::CreateUdmabufSurface(*desc);
  if (!importedSurface) {
    LOGDMABUF((
        "SurfaceFactory_UDMABUF::CanCreateSurface() failed to import surface."));
    return false;
  }
  if (!importedSurface->CreateTextures(&gl)) {
    LOGDMABUF(
        ("SurfaceFactory_UDMABUF::CanCreateSurface() failed to create texture "
         "over surface."));
    return false;
  }
  return true;
}

SurfaceFactory_UDMABUF::SurfaceFactory_UDMABUF(GLContext& gl)
    : SurfaceFactory({&gl, SharedSurfaceType::EGLSurfaceDMABUF,
                      layers::TextureType::DMABUF, true}) {}
}  // namespace mozilla::gl
