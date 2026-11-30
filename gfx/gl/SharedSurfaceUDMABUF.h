/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef SHARED_SURFACE_UDMABUF_H_
#define SHARED_SURFACE_UDMABUF_H_

#include "SharedSurface.h"
#include "mozilla/widget/UdmabufSurface.h"

namespace mozilla {
namespace gl {

class GLContext;

class SharedSurface_UDMABUF final : public SharedSurface {
 public:
  const RefPtr<UdmabufSurface> mSurface;

  static UniquePtr<SharedSurface_UDMABUF> Create(const SharedSurfaceDesc&);

 private:
  SharedSurface_UDMABUF(const SharedSurfaceDesc&, UniquePtr<MozFramebuffer>,
                       RefPtr<UdmabufSurface>);

  void UpdateProdTexture(const MutexAutoLock& curAutoLock);

 public:
  virtual ~SharedSurface_UDMABUF();

  // Exclusive Content/WebGL lock/unlock of surface for write
  virtual void LockProdImpl() override {}
  virtual void UnlockProdImpl() override {}

  // Non-exclusive Content/WebGL lock/unlock of surface for write
  virtual void ProducerAcquireImpl() override {}
  virtual void ProducerReleaseImpl() override;

  // Non-exclusive Content/WebGL lock/unlock for read from surface
  virtual void ProducerReadAcquireImpl() override {}
  virtual void ProducerReadReleaseImpl() override {}

  Maybe<layers::SurfaceDescriptor> ToSurfaceDescriptor() override;

  void WaitForBufferOwnership() override;
};

class SurfaceFactory_UDMABUF : public SurfaceFactory {
 public:
  static UniquePtr<SurfaceFactory_UDMABUF> Create(GLContext& gl);

  explicit SurfaceFactory_UDMABUF(GLContext&);

  bool SupportsCspaces() const override { return true; }

 public:
  virtual UniquePtr<SharedSurface> CreateSharedImpl(
      const SharedSurfaceDesc& desc) override {
    return SharedSurface_UDMABUF::Create(desc);
  }

  bool CanCreateSurface(GLContext& gl);
};

}  // namespace gl

}  // namespace mozilla

#endif /* SHARED_SURFACE_UDMABUF_H_ */
