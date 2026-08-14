//
// Created by Enrique on 30/10/2021.
//

#include "Buffer.h"
#include <Def/BufferType.h>

namespace scraphat::render::vulkan
{
    template<class T>
    Buffer<T>::Buffer(shared_ptr<Globals> globals, int maxAmountInstances)
    {
        _buffMan = make_shared<BufferManager>(globals, uint32_t(maxAmountInstances), uint32_t(sizeof(T)));
        _buffers.resize(maxAmountInstances);
    }

    template<class T>
    void Buffer<T>::set(T buffer)
    {
        _buffers[_buffMan->getIdx()] = buffer;
    }

    template<class T>
    void Buffer<T>::set(int idx, T buffer)
    {
        _buffMan->setIdx(idx);
        _buffers[idx] = buffer;
    }

    template<class T>
    T* Buffer<T>::get()
    {
        return &_buffers[_buffMan->getIdx()];
    }

    template<class T>
    T* Buffer<T>::get(int idx)
    {
        return &_buffers[idx];
    }

    template<class T>
    shared_ptr<BufferManager> Buffer<T>::getBufferManager()
    {
        return _buffMan;
    }

    /********************** No need to call this TemplateFunction() function,*************************/
    /********************** it's just to avoid link error on instantiate templates. *****************/
    /*
    void TemplateFunction()
    {
        auto c = Buffer<CameraBufferType>(make_shared<Globals>(),1);
        c.get();
        c.get(0);
        c.getBufferManager();
        c.set(CameraBufferType());
        c.set(0,CameraBufferType());

        auto l = Buffer<LightBufferType>(make_shared<Globals>(),1);
        l.get();
        l.get(0);
        l.getBufferManager();
        l.set(LightBufferType());
        l.set(0,LightBufferType());

        auto r = Buffer<ResolutionBufferType>(make_shared<Globals>(),1);
        r.get();
        r.get(0);
        r.getBufferManager();
        r.set(ResolutionBufferType());
        r.set(0,ResolutionBufferType());

        auto rp = Buffer<RenderParamsBufferType>(make_shared<Globals>(),1);
        rp.get();
        rp.get(0);
        rp.getBufferManager();
        rp.set(RenderParamsBufferType());
        rp.set(0,RenderParamsBufferType());


        auto p = Buffer<ProjectionsBufferType>(make_shared<Globals>(),1);
        p.get();
        p.get(0);
        p.getBufferManager();
        p.set(ProjectionsBufferType());
        p.set(0,ProjectionsBufferType());

        auto s = Buffer<ShaderBufferType>(make_shared<Globals>(),1);
        s.get(0);
        s.get();
        s.getBufferManager();
        s.set(ShaderBufferType());
        s.set(0,ShaderBufferType());

        auto d = Buffer<DoubleSidedBufferType>(make_shared<Globals>(),1);
        d.get(0);
        d.get();
        d.getBufferManager();
        d.set(DoubleSidedBufferType());
        d.set(0,DoubleSidedBufferType());

        auto g = Buffer<GaussianBufferType>(make_shared<Globals>(),1);
        g.get(0);
        g.get();
        g.getBufferManager();
        g.set(GaussianBufferType());
        g.set(0,GaussianBufferType());

        auto pb = Buffer<PoissonBufferType>(make_shared<Globals>(),1);
        pb.get(0);
        pb.get();
        pb.getBufferManager();
        pb.set(PoissonBufferType());
        pb.set(0,PoissonBufferType());

        auto m = Buffer<ModelBufferType>(make_shared<Globals>(),1);
        m.get(0);
        m.get();
        m.getBufferManager();
        m.set(ModelBufferType());
        m.set(0,ModelBufferType());
    }
     */
}