#pragma once

#include <memory>
#include <vector>
#include <string>
#include <vector>
#include "Def/RENDER_MODEL_TYPE.h"
#include "VKModel.h"
#include <stdio.h>
#include <Renderer/BoundingBox.h>
#include <Def/BufferType.h>
#include <Def/Face.h>
#include <Mesh/mesh_enums.h>
#include <Core/Globals.h>
#include <ResourcesManager/TextureLibraryCreator.h>


using namespace std;

namespace scraphat::render::vulkan
{
    /**
     * A model is composed of a mesh and the material information required to render an object on screen.
     * Currently a model supports two materials: Flat and Textured
     */
    class IModel
    {
    public:
        typedef std::shared_ptr<IModel> SPtr;
        typedef shared_ptr<vector<SPtr>> SVectorPtr;

        // Creates the model
        // uint32_t vertexCount: Number of vertices in the model's mesh
        // uint32_t faceCount: Number of faces in the model's mesh
        // amountFields: amount of fields for the vertex shader..
        IModel(shared_ptr<Globals> global, uint32_t vertexCount, uint32_t faceCount, bool createIndices = false);

        //add the layout data to describe the element orders like:
        //{ "POSITION", DXGI_FORMAT_R32G32B32_FLOAT, D3D11_INPUT_PER_VERTEX_DATA, 12 }
        //void setLayoutData(int idx, VS_INPUT_ELEMENT_DATA data);

        size_t getId() const;

        void setTwoSidedRender(bool twoSided);

        bool getTwoSidedRender() const;

        //VS_INPUT_ELEMENT_DATA getLayoutData(int idx);

        void setFace(uint32_t face, uint32_t a, uint32_t b, uint32_t c);

        Face getFace(uint32_t index);

        void setMeshIdx(size_t meshIdx);
        size_t getMeshIdx() const;

        // Return the vertex count of the model
        uint32_t getVertexCount() const;

        uint32_t getFaceCount();

	    shared_ptr<VKModel> getModel();

        bool getCreateIndexes() const;

        void updateViewMatrix(glm::mat4x4 view);
        void updateViewProjections(glm::mat4x4 proj);
        void updateViewWorld(glm::mat4x4 world);

        RENDER_MODEL_TYPE getModelType();

        void setRenderModelType(RENDER_MODEL_TYPE renderModel);

        virtual void setPosition(uint32_t index, float x, float y, float z) = 0;

        BoundingBox getBoundingBox();

	    vk::VertexInputBindingDescription getBindingDescription();

	    shared_ptr<std::vector<vk::VertexInputAttributeDescription>> getAttributeDescription();

        void setExposure(float exposure);

        void build(shared_ptr<TextureLibraryCreator> texturesLib);

    protected:
	    RENDER_MODEL_TYPE _modelType;

	    bool _twoSidedRender = true;

	    shared_ptr<VKModel> _model = nullptr;

	    // Indicates that the bounding box must be updated
	    bool mustUpdateBB_ = false;

	    // Bounding box of the model
	    BoundingBox _boundingBox;

	    bool _builtResources = false;

	    // Model's mesh vertex count
	    uint32_t _vertexCount = 0;

	    // Model's mesh face count
	    uint32_t _faceCount = 0;

	    bool _createIndexes = false;

	    vector<uint32_t> _indexes;

	    //unique id of each model in the system..
	    size_t _id;

	    virtual void calculateBoundingBox() = 0;

	    // Builds the resources needed for rendering
	    // ResourceFactory* factory: Factory that will build all resources we require
	    virtual void buildResources(shared_ptr<TextureLibraryCreator> texturesLib) = 0;

	    size_t _originalMeshIdx;
	    float _exposure;

	    shared_ptr<Globals> _globals;
    };

}
