//
// Created by Enrique on 03/02/2022.
//

#include "Mesh/Normal.h"
#include "Mesh/TextureVertex.h"
#include "Mesh/Vertex3D.h"
#include "Mesh/MeshTriangle.h"
#include "Mesh/MultiElementMesh.h"
#include "Mesh/MeshElement.h"
#include "Texture/TextureHolder.h"
#include "Texture/TextureSlot.h"
#include "Texture/SlotManager.h"
#include "Texture/Material.h"
#include "Texture/MaterialManager.h"
#include <gtest/gtest.h>
#include "Mesh/mesh_enums.h"

struct NormalTest : testing::Test
{
    Normal* normal;

    NormalTest()
    {
        normal = new Normal(1.0f,2.0f,3.0f);
    }

    ~NormalTest()
    {
        delete normal;
    }
};

struct TextureVertexTest : testing::Test
{
    TextureVertex* texture;

    TextureVertexTest()
    {
        texture = new TextureVertex(0.1f, 0.2f);
    }

    ~TextureVertexTest()
    {
        delete texture;
    }
};

struct Vertex3DTest : testing::Test
{
    Vertex3D* vertex;

    Vertex3DTest()
    {
        vertex = new Vertex3D(0.1f, 0.2f,0.3f);
    }

    ~Vertex3DTest()
    {
        delete vertex;
    }
};

struct MeshTriangleTest : testing::Test
{
    MeshTriangle* triangle;

    MeshTriangleTest()
    {
        triangle = new MeshTriangle(1,2,3);
    }

    ~MeshTriangleTest()
    {
        delete triangle;
    }
};

struct MeshElementTest : testing::Test
{
    MeshElement* element;

    MeshElementTest()
    {
        element = new MeshElement(1,5);
    }

    ~MeshElementTest()
    {
        delete element;
    }
};

struct MultiElementMeshTest : testing::Test
{
    MultiElementMesh* mesh;

    MultiElementMeshTest()
    {
        mesh = new MultiElementMesh();
    }

    ~MultiElementMeshTest()
    {
        delete mesh;
    }
};

struct MeshTest : testing::Test
{
    Mesh* mesh;

    MeshTest()
    {
        mesh = new Mesh(6,2,2,3,MESH_TYPE::EXTENDED_NO_INDEXED);
    }

    ~MeshTest()
    {
        delete mesh;
    }
};

struct TextureMapTest : testing::Test
{
    TextureSlot* texture;

    TextureMapTest()
    {
        texture = new TextureSlot();
    }

    ~TextureMapTest()
    {
        delete texture;
    }
};

struct TextureHolderTest : testing::Test
{
    TextureHolder* texture;

    TextureHolderTest()
    {
        texture = new TextureHolder(5);
    }

    ~TextureHolderTest()
    {
        delete texture;
    }
};

struct SlotManagerTest : testing::Test
{
    SlotManager* manager;

    SlotManagerTest()
    {
        manager = new SlotManager();
    }

    ~SlotManagerTest()
    {
        delete manager;
    }
};

struct MaterialTest : testing::Test
{
    Material* material;

    MaterialTest()
    {
        material = new Material();
    }

    ~MaterialTest()
    {
        delete material;
    }
};

struct MaterialManagerTest : testing::Test
{
    MaterialManager* material;

    MaterialManagerTest()
    {
        material = new MaterialManager();
    }

    ~MaterialManagerTest()
    {
        delete material;
    }
};

TEST_F(NormalTest, init)
{
EXPECT_EQ(normal->x, 1);
EXPECT_EQ(normal->y, 2);
EXPECT_EQ(normal->z, 3);
}

TEST_F(TextureVertexTest, init)
{
EXPECT_EQ(texture->u, 0.1f);
EXPECT_EQ(texture->v, 0.2f);
}

TEST_F(Vertex3DTest, init)
{
EXPECT_EQ(vertex->x, 0.1f);
EXPECT_EQ(vertex->y, 0.2f);
EXPECT_EQ(vertex->z, 0.3f);
}

TEST_F(MeshTriangleTest, init)
{
EXPECT_EQ(triangle->idx1, 1);
EXPECT_EQ(triangle->idx2, 2);
EXPECT_EQ(triangle->idx3, 3);
}

TEST_F(MeshTest, Init)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
//6,2,2,3
EXPECT_EQ(mesh->getMeshTriangleIdxQtty(), 3);
EXPECT_EQ(mesh->getMeshVertexQtty(), 6);
EXPECT_EQ(mesh->getNormalQtty(), 2);
EXPECT_EQ(mesh->getTextureVertexQtty(), 2);
EXPECT_EQ(mesh->getMeshTriangleQtty(), 3);
EXPECT_EQ(mesh->getTensionValuesQtty(), 0);
}

TEST_F(MeshTest, SetGetCoords)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
auto coords = mesh->getMeshCoords();
EXPECT_EQ(coords->capacity(), 6);
EXPECT_EQ(coords->size(), 0);

coords->push_back(make_shared<Vertex3D>(0.1f, 0.2f, 0.3f));
coords->push_back(make_shared<Vertex3D>(0.4f, 0.5f, 0.6f));
coords->push_back(make_shared<Vertex3D>(0.7f, 0.8f, 0.9f));
coords->push_back(make_shared<Vertex3D>(0.11f, 0.12f, 0.13f));
coords->push_back(make_shared<Vertex3D>(0.14f, 0.15f, 0.16f));
coords->push_back(make_shared<Vertex3D>(0.17f, 0.18f, 0.19f));

EXPECT_EQ(mesh->getMeshCoords()->capacity(), 6);
EXPECT_EQ(mesh->getMeshVertexQtty(), 6);
EXPECT_EQ(mesh->getMeshCoords()->size(), 6);
EXPECT_EQ(mesh->getMeshCoords()->at(0)->x, 0.1f);
EXPECT_EQ(mesh->getMeshCoords()->at(0)->y, 0.2f);
EXPECT_EQ(mesh->getMeshCoords()->at(0)->z, 0.3f);

EXPECT_EQ(mesh->getMeshCoords()->at(1)->x, 0.4f);
EXPECT_EQ(mesh->getMeshCoords()->at(1)->y, 0.5f);
EXPECT_EQ(mesh->getMeshCoords()->at(1)->z, 0.6f);

EXPECT_EQ(mesh->getMeshCoords()->at(2)->x, 0.7f);
EXPECT_EQ(mesh->getMeshCoords()->at(2)->y, 0.8f);
EXPECT_EQ(mesh->getMeshCoords()->at(2)->z, 0.9f);

EXPECT_EQ(mesh->getMeshCoords()->at(3)->x, 0.11f);
EXPECT_EQ(mesh->getMeshCoords()->at(3)->y, 0.12f);
EXPECT_EQ(mesh->getMeshCoords()->at(3)->z, 0.13f);

EXPECT_EQ(mesh->getMeshCoords()->at(4)->x, 0.14f);
EXPECT_EQ(mesh->getMeshCoords()->at(4)->y, 0.15f);
EXPECT_EQ(mesh->getMeshCoords()->at(4)->z, 0.16f);

EXPECT_EQ(mesh->getMeshCoords()->at(5)->x, 0.17f);
EXPECT_EQ(mesh->getMeshCoords()->at(5)->y, 0.18f);
EXPECT_EQ(mesh->getMeshCoords()->at(5)->z, 0.19f);
}

TEST_F(MeshTest, TriangleIdxSetGet)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
auto triangleIdx = mesh->getMeshTriangleIndexes();
EXPECT_EQ(triangleIdx->capacity(), 3);
EXPECT_EQ(triangleIdx->size(), 0);

triangleIdx->push_back(make_shared<MeshTriangle>(0, 1, 2));
triangleIdx->push_back(make_shared<MeshTriangle>(3, 4, 5));
triangleIdx->push_back(make_shared<MeshTriangle>(0, 2, 4));

EXPECT_EQ(mesh->getMeshTriangleIndexes()->capacity(), 3);
EXPECT_EQ(mesh->getMeshTriangleIdxQtty(), 3);
EXPECT_EQ(mesh->getMeshTriangleQtty(), 3);
EXPECT_EQ(mesh->getMeshTriangleIndexes()->size(), 3);

EXPECT_EQ(triangleIdx->at(0)->idx1, 0);
EXPECT_EQ(triangleIdx->at(0)->idx2, 1);
EXPECT_EQ(triangleIdx->at(0)->idx3, 2);

EXPECT_EQ(triangleIdx->at(1)->idx1, 3);
EXPECT_EQ(triangleIdx->at(1)->idx2, 4);
EXPECT_EQ(triangleIdx->at(1)->idx3, 5);

EXPECT_EQ(triangleIdx->at(2)->idx1, 0);
EXPECT_EQ(triangleIdx->at(2)->idx2, 2);
EXPECT_EQ(triangleIdx->at(2)->idx3, 4);
}


TEST_F(MeshTest, NormalCoordsSetGet)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
auto coords = mesh->getNormalsCoords();
EXPECT_EQ(coords->capacity(), 2);
EXPECT_EQ(coords->size(), 0);

coords->push_back(make_shared<Normal>(0.1f, 0.2f, 0.3f));
coords->push_back(make_shared<Normal>(0.4f, 0.5f, 0.6f));

EXPECT_EQ(mesh->getNormalsCoords()->capacity(), 2);
EXPECT_EQ(mesh->getNormalQtty(), 2);
EXPECT_EQ(mesh->getNormalsCoords()->size(), 2);

EXPECT_EQ(mesh->getNormalsCoords()->at(0)->x, 0.1f);
EXPECT_EQ(mesh->getNormalsCoords()->at(0)->y, 0.2f);
EXPECT_EQ(mesh->getNormalsCoords()->at(0)->z, 0.3f);

EXPECT_EQ(mesh->getNormalsCoords()->at(1)->x, 0.4f);
EXPECT_EQ(mesh->getNormalsCoords()->at(1)->y, 0.5f);
EXPECT_EQ(mesh->getNormalsCoords()->at(1)->z, 0.6f);
}

TEST_F(MeshTest, TextureCoordsSetGet)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
auto coords = mesh->getTextureCoords();
EXPECT_EQ(coords->capacity(), 2);
EXPECT_EQ(coords->size(), 0);

coords->push_back(make_shared<TextureVertex>(0.1f, 0.2f));
coords->push_back(make_shared<TextureVertex>(0.4f, 0.5f));

EXPECT_EQ(mesh->getTextureCoords()->capacity(), 2);
EXPECT_EQ(mesh->getTextureVertexQtty(), 2);
EXPECT_EQ(mesh->getTextureCoords()->size(), 2);

EXPECT_EQ(mesh->getTextureCoords()->at(0)->u, 0.1f);
EXPECT_EQ(mesh->getTextureCoords()->at(0)->v, 0.2f);

EXPECT_EQ(mesh->getTextureCoords()->at(1)->u, 0.4f);
EXPECT_EQ(mesh->getTextureCoords()->at(1)->v, 0.5f);
}

TEST_F(MeshTest, TextureTriangleIdxSetGet)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
auto idx = mesh->getTextureTriangleIndexes();
EXPECT_EQ(idx->capacity(), 3);
EXPECT_EQ(idx->size(), 0);

idx->push_back(make_shared<MeshTriangle>(0, 1, 1));
idx->push_back(make_shared<MeshTriangle>(1, 1, 1));
idx->push_back(make_shared<MeshTriangle>(0, 0, 0));

EXPECT_EQ(mesh->getTextureTriangleIndexes()->capacity(), 3);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->size(), 3);

EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(0)->idx1, 0);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(0)->idx2, 1);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(0)->idx3, 1);

EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(1)->idx1, 1);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(1)->idx2, 1);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(1)->idx3, 1);

EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(2)->idx1, 0);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(2)->idx2, 0);
EXPECT_EQ(mesh->getTextureTriangleIndexes()->at(2)->idx3, 0);
}


TEST_F(MeshTest, MeshTypeStorageINDEXED_MESH)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::INDEXED_MESH);

auto triangleIdx = mesh->getMeshTriangleIndexes();

triangleIdx->push_back(make_shared<MeshTriangle>(0, 1, 2));
triangleIdx->push_back(make_shared<MeshTriangle>(3, 4, 5));
triangleIdx->push_back(make_shared<MeshTriangle>(0, 2, 4));

auto normal = mesh->getNormalTriangleIndexes();
auto text = mesh->getTextureTriangleIndexes();

EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(text->size(), 0);
EXPECT_EQ(text->capacity(), 3);
}


TEST_F(MeshTest, MeshTypeStorageEXTENDED_NO_INDEXED)
{
mesh->setMeshType(MESH_TYPE::EXTENDED_NO_INDEXED);
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::EXTENDED_NO_INDEXED);
auto triangleIdx = mesh->getMeshTriangleIndexes();

triangleIdx->push_back(make_shared<MeshTriangle>(0, 1, 2));
triangleIdx->push_back(make_shared<MeshTriangle>(3, 4, 5));
triangleIdx->push_back(make_shared<MeshTriangle>(0, 2, 4));

auto normal = mesh->getNormalTriangleIndexes();
auto text = mesh->getTextureTriangleIndexes();

EXPECT_EQ(normal->capacity(), 0);
EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(text->capacity(), 0);
EXPECT_EQ(text->size(), 0);
}

TEST_F(MeshTest, MeshINDEXED_MESHtoEXTENDED_NO_INDEXED)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::INDEXED_MESH);

auto normal = mesh->getNormalTriangleIndexes();
auto text = mesh->getTextureTriangleIndexes();

EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(text->capacity(), 3);
EXPECT_EQ(text->size(), 0);

normal->push_back(make_shared<MeshTriangle>(1, 0, 0));
normal->push_back(make_shared<MeshTriangle>(0, 1, 0));
normal->push_back(make_shared<MeshTriangle>(0, 0, 1));

text->push_back(make_shared<MeshTriangle>(1, 0, 0));
text->push_back(make_shared<MeshTriangle>(0, 1, 0));
text->push_back(make_shared<MeshTriangle>(0, 0, 1));

EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(normal->size(), 3);
EXPECT_EQ(text->capacity(), 3);
EXPECT_EQ(text->size(), 3);

mesh->setMeshType(MESH_TYPE::EXTENDED_NO_INDEXED);
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::EXTENDED_NO_INDEXED);

EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(text->capacity(), 3);
EXPECT_EQ(text->size(), 0);
}

TEST_F(MeshTest, MeshEXTENDED_NO_INDEXEDtoINDEXED_MESH)
{
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::EXTENDED_NO_INDEXED);

auto normal = mesh->getNormalTriangleIndexes();
auto text = mesh->getTextureTriangleIndexes();

EXPECT_EQ(normal->capacity(), 0);
EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(text->capacity(), 0);
EXPECT_EQ(text->size(), 0);

mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
EXPECT_EQ(mesh->getMeshType(), MESH_TYPE::INDEXED_MESH);

EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(normal->size(), 0);
EXPECT_EQ(text->capacity(), 3);
EXPECT_EQ(text->size(), 0);

normal->push_back(make_shared<MeshTriangle>(1, 0, 0));
normal->push_back(make_shared<MeshTriangle>(0, 1, 0));
normal->push_back(make_shared<MeshTriangle>(0, 0, 1));

text->push_back(make_shared<MeshTriangle>(1, 0, 0));
text->push_back(make_shared<MeshTriangle>(0, 1, 0));
text->push_back(make_shared<MeshTriangle>(0, 0, 1));

EXPECT_EQ(normal->capacity(), 3);
EXPECT_EQ(normal->size(), 3);
EXPECT_EQ(text->capacity(), 3);
EXPECT_EQ(text->size(), 3);


}

TEST_F(TextureMapTest, SetGetColor)
{
texture->setColor(0.1f, 0.2f, 0.3f, 0.4f);
EXPECT_EQ(texture->getColor().r, 0.1f);
EXPECT_EQ(texture->getColor().g, 0.2f);
EXPECT_EQ(texture->getColor().b, 0.3f);
EXPECT_EQ(texture->getColor().a, 0.4f);
EXPECT_EQ(texture->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
}

TEST_F(TextureMapTest, SetGetPath)
{
texture->setPath("tester");
EXPECT_EQ(texture->getPath(), "tester");
EXPECT_EQ(texture->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
}

TEST_F(TextureMapTest, SetPathSetColor)
{
texture->setPath("tester");
EXPECT_EQ(texture->getPath(), "tester");
EXPECT_EQ(texture->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);

texture->setColor(0.1f, 0.2f, 0.3f, 0.4f);
EXPECT_EQ(texture->getColor().r, 0.1f);
EXPECT_EQ(texture->getColor().g, 0.2f);
EXPECT_EQ(texture->getColor().b, 0.3f);
EXPECT_EQ(texture->getColor().a, 0.4f);
EXPECT_EQ(texture->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);

EXPECT_EQ(texture->getPath(), "");
EXPECT_EQ(texture->getPath().size(),0);
}


TEST_F(TextureHolderTest, Init)
{
EXPECT_EQ(texture->getTextures()->size(),0);
EXPECT_EQ(texture->getTextures()->capacity(), 5);
}

TEST_F(TextureHolderTest, AddGetTexture)
{
shared_ptr<TextureSlot> t = make_shared<TextureSlot>();
shared_ptr<TextureSlot> t1 = make_shared<TextureSlot>();
t->setColor(0.1f, 0.2f, 0.3f, 0.4f);
t1->setPath("testing");

texture->addTexture(t);
EXPECT_EQ(texture->getTextures()->size(), 1);
EXPECT_EQ(texture->getTextures()->capacity(), 5);

texture->addTexture(t1);
EXPECT_EQ(texture->getTextures()->size(), 2);
EXPECT_EQ(texture->getTextures()->capacity(), 5);

EXPECT_NE(texture->getTexture(0), nullptr);
EXPECT_NE(texture->getTexture(1), nullptr);

EXPECT_EQ(texture->getTexture(0)->getColor().r, 0.1f);
EXPECT_EQ(texture->getTexture(0)->getColor().g, 0.2f);
EXPECT_EQ(texture->getTexture(0)->getColor().b, 0.3f);
EXPECT_EQ(texture->getTexture(0)->getColor().a, 0.4f);
EXPECT_EQ(texture->getTexture(0)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);

EXPECT_EQ(texture->getTexture(1)->getPath(), "testing");
EXPECT_EQ(texture->getTexture(1)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
}

TEST_F(TextureHolderTest, SetGetTextures)
{
shared_ptr<TextureSlot> t = make_shared<TextureSlot>();
shared_ptr<TextureSlot> t1 = make_shared<TextureSlot>();
t->setColor(0.1f, 0.2f, 0.3f, 0.4f);
t1->setPath("testing");
shared_ptr<vector<shared_ptr<TextureSlot>>> textures = make_shared<vector<shared_ptr<TextureSlot>>>();
textures->reserve(10);

textures->push_back(t);
textures->push_back(t1);

texture->setTextures(textures);

EXPECT_EQ(texture->getTextures()->size(), 2);
EXPECT_EQ(texture->getTextures()->capacity(), 10);

EXPECT_EQ(texture->getTexture(0)->getColor().r, 0.1f);
EXPECT_EQ(texture->getTexture(0)->getColor().g, 0.2f);
EXPECT_EQ(texture->getTexture(0)->getColor().b, 0.3f);
EXPECT_EQ(texture->getTexture(0)->getColor().a, 0.4f);
EXPECT_EQ(texture->getTexture(0)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);

EXPECT_EQ(texture->getTexture(1)->getPath(), "testing");
EXPECT_EQ(texture->getTexture(1)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
}

TEST_F(MeshElementTest, InitSetGet)
{
EXPECT_EQ(element->getAmount(), 5);
EXPECT_EQ(element->getStartIdx(), 1);
EXPECT_EQ(element->getEndIdx(), 5);

element->setAmount(2);
EXPECT_EQ(element->getAmount(), 2);
EXPECT_EQ(element->getStartIdx(), 1);
EXPECT_EQ(element->getEndIdx(), 2);

element->setStartIdx(2);
EXPECT_EQ(element->getAmount(), 2);
EXPECT_EQ(element->getStartIdx(), 2);
EXPECT_EQ(element->getEndIdx(), 3);

element->setEndIdx(6);
EXPECT_EQ(element->getAmount(), 5);
EXPECT_EQ(element->getStartIdx(), 2);
EXPECT_EQ(element->getEndIdx(), 6);
}

TEST_F(MeshElementTest, SetGetTexture)
{
shared_ptr<TextureSlot> t = make_shared<TextureSlot>();
shared_ptr<TextureSlot> t1 = make_shared<TextureSlot>();
t->setColor(0.1f, 0.2f, 0.3f, 0.4f);

element->addTexture(TEXTURE_TYPE::TEXTURE_ALBEDO, t);
EXPECT_EQ(element->getTexture(TEXTURE_TYPE::TEXTURE_ALBEDO, 0), t);
}

TEST_F(MeshElementTest, SetGetTextures)
{
shared_ptr<TextureSlot> t = make_shared<TextureSlot>();
shared_ptr<TextureSlot> t1 = make_shared<TextureSlot>();
t->setColor(0.1f, 0.2f, 0.3f, 0.4f);
t1->setPath("testing");
shared_ptr<TextureHolder> textures = make_shared<TextureHolder>();
textures->addTexture(t);
textures->addTexture(t1);

element->setTextures(TEXTURE_TYPE::TEXTURE_AO, textures);
element->setTextures(TEXTURE_TYPE::TEXTURE_METALNESS, textures);

EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_AO)->size(), 2);
EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_ALBEDO), nullptr);
EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_AO), textures);
EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_METALNESS), textures);
EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_NORMAL_MAP), nullptr);
EXPECT_EQ(element->getTextures(TEXTURE_TYPE::TEXTURE_ROUGHNESS), nullptr);
}

TEST_F(SlotManagerTest, Init)
{
EXPECT_EQ(manager->getSlotQtty(),0);
}

TEST_F(SlotManagerTest, AddGetSlot)
{
TextureSlot::SPtr slot = make_shared<TextureSlot>();
slot->setColor(1, 1, 1, 1);

TextureSlot::SPtr slot1 = make_shared<TextureSlot>();
slot1->setPath("test");

manager->addSlot(slot);
manager->addSlot(slot1);
EXPECT_EQ(manager->getSlotQtty(), 2);
EXPECT_EQ(manager->getSlot(0), slot);
EXPECT_EQ(manager->getSlot(1), slot1);
}

TEST_F(MaterialTest, Init)
{
EXPECT_EQ(material->getDescription(),"");
EXPECT_EQ(material->getID(), 0);
EXPECT_EQ(material->getSlotQtty(), PREDEFINED_MATERIAL_NUMBERS);
}

TEST_F(MaterialTest, GetSet)
{
TextureSlot::SPtr slot = make_shared<TextureSlot>();
slot->setColor(1, 1, 1, 1);

TextureSlot::SPtr slot1 = make_shared<TextureSlot>();
slot1->setPath("test");

material->setDescription("testing");
material->setID(10);
material->addSlot(TEXTURE_TYPE::TEXTURE_ALBEDO, slot);
material->addSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP, slot1);

EXPECT_EQ(material->getDescription(), "testing");
EXPECT_EQ(material->getID(), 10);
EXPECT_EQ(material->getSlotQtty(), PREDEFINED_MATERIAL_NUMBERS);
EXPECT_EQ(material->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO), slot);
EXPECT_EQ(material->getSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP), slot1);
}


TEST_F(MaterialManagerTest, Init)
{
EXPECT_EQ(material->getMaterialQtty(), 0);
EXPECT_EQ(material->getMaterialById(0), nullptr);
EXPECT_EQ(material->getMaterialByIdx(0), nullptr);
EXPECT_EQ(material->getSlotNumber(), 0);
}

TEST_F(MaterialManagerTest, GetSetMaterial)
{

TextureSlot::SPtr slot = make_shared<TextureSlot>();
slot->setColor(1, 1, 1, 1);

TextureSlot::SPtr slot1 = make_shared<TextureSlot>();
slot1->setPath("test");

Material::SPtr mat = make_shared<Material>();
mat->setDescription("testing");
mat->setID(10);
mat->addSlot(TEXTURE_TYPE::TEXTURE_ALBEDO, slot);
mat->addSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP, slot1);

material->addMaterial(mat);
EXPECT_EQ(material->getMaterialQtty(), 1);
EXPECT_EQ(material->getMaterialById(0), nullptr);
EXPECT_EQ(material->getMaterialByIdx(0), mat);
EXPECT_EQ(material->getMaterialById(10), mat);
EXPECT_EQ(material->getMaterialByIdx(10), nullptr);
}

TEST_F(MaterialManagerTest, GetSetSlot)
{
TextureSlot::SPtr slot = make_shared<TextureSlot>();
slot->setColor(1, 1, 1, 1);

TextureSlot::SPtr slot1 = make_shared<TextureSlot>();
slot1->setPath("test");

material->getSlotManager()->addSlot(slot);
EXPECT_EQ(material->getMaterialQtty(), 0);
EXPECT_EQ(material->getMaterialById(0), nullptr);
EXPECT_EQ(material->getMaterialByIdx(0), nullptr);
EXPECT_EQ(material->getSlotNumber(), 1);
}

TEST_F(MaterialManagerTest, GetSetSlotMaterial)
{
TextureSlot::SPtr slot = make_shared<TextureSlot>();
slot->setColor(1, 1, 1, 1);

TextureSlot::SPtr slot1 = make_shared<TextureSlot>();
slot1->setPath("test");

Material::SPtr mat = make_shared<Material>();
mat->setDescription("testing");
mat->setID(10);
mat->addSlot(TEXTURE_TYPE::TEXTURE_ALBEDO, slot);
mat->addSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP, slot1);

material->addMaterial(mat);
EXPECT_EQ(material->getMaterialQtty(), 1);
EXPECT_EQ(material->getMaterialById(0), nullptr);
EXPECT_EQ(material->getMaterialByIdx(0), mat);
EXPECT_EQ(material->getMaterialById(10), mat);
EXPECT_EQ(material->getMaterialByIdx(10), nullptr);

material->getSlotManager()->addSlot(slot);
EXPECT_EQ(material->getSlotNumber(), 1);

material->getSlotManager()->addSlot(slot1);
EXPECT_EQ(material->getSlotNumber(), 2);

EXPECT_EQ(material->getMaterialQtty(), 1);
}

TEST_F(MeshTest, SetGetTension)
{
mesh->setMeshType(MESH_TYPE::INDEXED_MESH);
mesh->setTensionValuesQtty(10, true);
auto tension = mesh->getTensionValues();
EXPECT_EQ(tension->size(), 0);
EXPECT_EQ(tension->capacity(), 10);

tension->push_back(0.1f);
tension->push_back(0.2f);
tension->push_back(0.3f);
tension->push_back(0.4f);
tension->push_back(0.5f);

EXPECT_EQ(mesh->getTensionValue(0), 0.1f);
EXPECT_EQ(mesh->getTensionValue(1), 0.2f);
EXPECT_EQ(mesh->getTensionValue(2), 0.3f);
EXPECT_EQ(mesh->getTensionValue(3), 0.4f);
EXPECT_EQ(mesh->getTensionValue(4), 0.5f);
}
