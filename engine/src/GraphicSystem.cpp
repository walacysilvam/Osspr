#include "GraphicSystem.h"
#include "SceneSystem.h"
#include <filesystem>
#include "RTSController.h"
#include <OGRE/Bites/OgreApplicationContext.h>

GraphicSystem::GraphicSystem() : OgreBites::ApplicationContext("OSSUARIVM (versao 0.0, prototype)") {}

void GraphicSystem::configureResources()
{
    using namespace Ogre;

    ResourceGroupManager& rgm = ResourceGroupManager::getSingleton();

    // 1. Resolver diretório do executável
    std::filesystem::path exeDir;

#if defined(__linux__)
    {
        char buf[4096];
        ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
        if (len == -1)
            throw std::runtime_error("Falha ao resolver /proc/self/exe");

        buf[len] = '\0';
        exeDir = std::filesystem::path(buf).parent_path();
    }
#else
    exeDir = std::filesystem::current_path();
#endif

    // 2. Caminhos das pastas de assets
    std::filesystem::path terrainPath   = exeDir / "assets/terrain";
    std::filesystem::path texturesPath  = exeDir / "assets/textures";
    std::filesystem::path materialsPath = exeDir / "assets/materials";
    std::filesystem::path meshesPath    = exeDir / "assets/meshes";

    // 3. Garantir que todas as pastas existem
    std::filesystem::create_directories(terrainPath);
    std::filesystem::create_directories(texturesPath);
    std::filesystem::create_directories(materialsPath);
    std::filesystem::create_directories(meshesPath);

    LogManager::getSingleton().logMessage(
        "Assets paths configurados: \n"
        "Terrain: " + terrainPath.string() + "\n" +
        "Textures: " + texturesPath.string() + "\n" +
        "Materials: " + materialsPath.string() + "\n" +
        "Meshes: " + meshesPath.string()
    );

    // 4. Registrar recursos apenas se ainda não registrados
    auto registerIfMissing = [&](const std::filesystem::path& path) {
        if (!rgm.resourceLocationExists(path.string(), "General"))
            rgm.addResourceLocation(path.string(), "FileSystem", "General", true);
    };

    registerIfMissing(terrainPath);
    registerIfMissing(texturesPath);
    registerIfMissing(materialsPath);
    registerIfMissing(meshesPath);

    // 5. Inicializar o grupo de recursos apenas uma vez
    if (!rgm.isResourceGroupInitialised("General"))
        rgm.initialiseResourceGroup("General");

    // 6. Validação explícita do heightmap
    if (!rgm.resourceExists("General", "mapa.png"))
        throw std::runtime_error("mapa.png não encontrado em " + terrainPath.string());
}

void GraphicSystem::setup()
{
    OgreBites::ApplicationContext::setup();
    configureResources(); // inicializa os resources
    addInputListener(&inputMgr);
    getRoot()->addFrameListener(this);

    Ogre::Root* root = getRoot();
    sceneMgr = root->createSceneManager();

    // registrando no RTSS
    auto* shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if (!shadergen) {
        Ogre::RTShader::ShaderGenerator::initialize();
        shadergen = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    }
    shadergen->setShaderCachePath("RTShaderCache");
    shadergen->addSceneManager(sceneMgr);

    // Iluminacao
    Ogre::Light* light = sceneMgr->createLight("MainLight");
    Ogre::SceneNode* lightNode = sceneMgr->getRootSceneNode()->createChildSceneNode();
    sceneMgr->setAmbientLight(Ogre::ColourValue(0.2f, 0.2f, 0.2f)); // luz ambiente(provisioria)
    // luzes
    light->setType(Ogre::Light::LT_DIRECTIONAL);
    light->setDiffuseColour(Ogre::ColourValue(0.8f, 0.8f, 0.8f));
    light->setSpecularColour(Ogre::ColourValue(0.0f, 0.0f, 0.0f));
    // light node
    lightNode->setPosition(0, 10, 15);
    lightNode->setDirection(Ogre::Vector3(0.55f, -0.3f, 0.75f).normalisedCopy());
    lightNode->attachObject(light);

    // posicionanmento inicial
    cameraNode = sceneMgr->getRootSceneNode()->createChildSceneNode();
    cameraNode->setPosition(2000, 1800, 2000);
    cameraNode->pitch(Ogre::Degree(-45));
    //cameraNode->lookAt(Ogre::Vector3::ZERO, Ogre::Node::TS_PARENT);

    // CAMERA
    mainCamera = sceneMgr->createCamera("MainCamera");
    mainCamera->setNearClipDistance(0.1f);
    mainCamera->setFOVy(Ogre::Degree(30));
    mainCamera->setAutoAspectRatio(true);
    cameraNode->attachObject(mainCamera); // Camera é anexado pelo RTSController.

    // VIEWPORT
    getRenderWindow()->addViewport(mainCamera);
    Ogre::ColourValue fadeColour(0.9f, 0.9f, 0.9f);
    //sceneMgr->setFog(Ogre::FOG_LINEAR, fadeColour, 0, 2000, 10000);
    sceneMgr->setFog(Ogre::FOG_NONE);
    sceneMgr->setSkyBox(true, "Examples/CloudyNoonSkyBox", 500, true);
    // controle de sombras
    sceneMgr->setShadowTechnique(Ogre::SHADOWTYPE_TEXTURE_MODULATIVE);
    sceneMgr->setShadowTextureSize(2048); // resolução da shadow map
    sceneMgr->setShadowColour(Ogre::ColourValue(0.9f, 0.9f, 0.9f)); // quão escura
    sceneMgr->setShadowFarDistance(8000); // até onde a sombra é renderizada

    // CONTROLE DE CAMERA COM RTSCONTROLLER !!!
    rtsController = std::make_unique<RTSController>(
        getRenderWindow(),
        mainCamera,
        cameraNode
        );
    addInputListener(rtsController.get());
}

bool GraphicSystem::frameRenderingQueued(const Ogre::FrameEvent& evt) {
    inputMgr.beginFrame();

    if (rtsController)
        rtsController->frameRenderingQueued(evt);

    if (inputMgr.isKeyPressed(Key::Escape)) {
        getRoot()->queueEndRendering();
        return false; // encerra o loop do render
    }

    return true;
}

void GraphicSystem::shutdown() { }
Ogre::SceneManager* GraphicSystem::getSceneManager() const { return sceneMgr; }