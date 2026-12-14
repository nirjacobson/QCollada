#include "collada.h"

#include "asset/perspectivecamera.h"
#include "asset/pointlight.h"
#include "instance/instancecamera.h"
#include "instance/instancelight.h"
#include "instance/instancegeometry.h"
#include "instance/instancecontroller.h"
#include "asset/controller/controller.h"
#include "asset/common/floatsource.h"
#include "asset/common/namesource.h"

QCollada::Collada::Collada()
  : _scene(nullptr)
{

}

QCollada::Collada::Collada(const QCollada::Collada& other)
  : _cameras(other._cameras)
  , _lights(other._lights)
  , _effects(other._effects)
  , _materials(other._materials)
  , _geometries(other._geometries)
  , _animations(other._animations)
  , _animationClips(other._animationClips)
  , _controllers(other._controllers)
  , _visualScenes(other._visualScenes)
  , _scene(other._scene)
{

}

QCollada::Collada::~Collada()
{
  for (const Camera* camera : _cameras.values()) {
    delete camera;
  }
  for (const Light* light : _lights.values()) {
    delete light;
  }
  for (const Effect* effect : _effects.values()) {
    delete effect;
  }
  for (const Material* material : _materials.values()) {
    delete material;
  }
  for (const Geometry* geometry : _geometries.values()) {
    delete geometry;
  }
  for (const Animation* animation : _animations.values()) {
    delete animation;
  }
  for (const AnimationClip* animationClip : _animationClips.values()) {
    delete animationClip;
  }
  for (const Controller* controller : _controllers.values()) {
    delete controller;
  }
  for (const VisualScene* visualScene : _visualScenes.values()) {
    delete visualScene;
  }

  if (_scene) {
    delete _scene;
  }
}

void QCollada::Collada::addCamera(const QString& id, Camera* camera)
{
  _cameras.insert(id, camera);
}

void QCollada::Collada::addLight(const QString& id, Light* light)
{
  _lights.insert(id, light);
}

void QCollada::Collada::addImage(const QString& id, QCollada::Image* image)
{
  _images.insert(id, image);
}

void QCollada::Collada::addEffect(const QString& id, Effect* effect)
{
  _effects.insert(id, effect);
}

void QCollada::Collada::addMaterial(const QString& id, Material* material)
{
  _materials.insert(id, material);
}

void QCollada::Collada::addGeometry(const QString& id, Geometry* geometry)
{
  _geometries.insert(id, geometry);
}

void QCollada::Collada::addAnimation(const QString& id, QCollada::Animation* animation)
{
  _animations.insert(id, animation);
}

void QCollada::Collada::addAnimationClip(const QString& id, QCollada::AnimationClip* animationClip)
{
  _animationClips.insert(id, animationClip);
}

void QCollada::Collada::addController(const QString& id, QCollada::Controller* controller)
{
  _controllers.insert(id, controller);
}

void QCollada::Collada::addVisualScene(const QString& id, VisualScene* visualScene)
{
  _visualScenes.insert(id, visualScene);
}

const QMap<QString, QCollada::Camera*>& QCollada::Collada::cameras() const
{
  return _cameras;
}

const QMap<QString, QCollada::Light*>& QCollada::Collada::lights() const
{
  return _lights;
}

const QMap<QString, QCollada::Image*>& QCollada::Collada::images() const
{
  return _images;
}

const QMap<QString, QCollada::Effect*>& QCollada::Collada::effects() const
{
  return _effects;
}

const QMap<QString, QCollada::Material*>& QCollada::Collada::materials() const
{
  return _materials;
}

const QMap<QString, QCollada::Geometry*>& QCollada::Collada::geometries() const
{
  return _geometries;
}

const QMap<QString, QCollada::Animation*>& QCollada::Collada::animations() const
{
  return _animations;
}

const QMap<QString, QCollada::AnimationClip*>& QCollada::Collada::animationClips() const
{
  return _animationClips;
}

const QMap<QString, QCollada::Controller*>& QCollada::Collada::controllers() const
{
  return _controllers;
}

const QMap<QString, QCollada::VisualScene*>& QCollada::Collada::visualScenes() const
{
  return _visualScenes;
}

const QCollada::Scene* QCollada::Collada::scene() const
{
  return _scene;
}

const QCollada::Asset* QCollada::Collada::resolve(const QString& url) const
{
  QString id = url.mid(1);
  for (auto it = _cameras.begin(); it != _cameras.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _lights.begin(); it != _lights.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _images.begin(); it != _images.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _effects.begin(); it != _effects.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _materials.begin(); it != _materials.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _geometries.begin(); it != _geometries.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _animations.begin(); it != _animations.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _animationClips.begin(); it != _animationClips.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _controllers.begin(); it != _controllers.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }
  for (auto it = _visualScenes.begin(); it != _visualScenes.end(); it++) {
    if(it.key() == id) {
      return it.value();
    }
  }

  return nullptr;
}

QCollada::Collada QCollada::Collada::parse(const QString& filename)
{
  Collada collada;

  QFile file(filename);
  QDomDocument document;

  if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    qDebug() << "Check your file";
    return collada;
  }
  document.setContent(&file);

  parseCollada(document, collada);

  return collada;
}

QDomDocument QCollada::Collada::marshal(const Collada &collada) {
  QDomDocument document;
  writeCollada(collada, document);

  return document;
}

QCollada::Collada & QCollada::Collada::operator=(Collada &other) {
  _cameras = other._cameras;
  _lights = other._lights;
  _effects = other._effects;
  _materials = other._materials;
  _geometries = other._geometries;
  _animations = other._animations;
  _animationClips = other._animationClips;
  _controllers = other._controllers;
  _visualScenes = other._visualScenes;
  _scene = other._scene;

  other._cameras.clear();
  other._lights.clear();
  other._effects.clear();
  other._materials.clear();
  other._geometries.clear();
  other._animations.clear();
  other._animationClips.clear();
  other._controllers.clear();
  other._visualScenes.clear();
  other._scene = nullptr;

  return *this;
}

void QCollada::Collada::parseCollada(QDomDocument& document, Collada& collada)
{
  parseColladaLibraryCameras(document, collada);
  parseColladaLibraryLights(document, collada);
  parseColladaLibraryImages(document, collada);
  parseColladaLibraryEffects(document, collada);
  parseColladaLibraryMaterials(document, collada);
  parseColladaLibraryGeometries(document, collada);
  parseColladaLibraryAnimations(document, collada);
  parseColladaLibraryAnimationClips(document, collada);
  parseColladaLibraryControllers(document, collada);
  parseColladaLibraryVisualScenes(document, collada);
  parseColladaScene(document, collada);

}

void QCollada::Collada::parseColladaLibraryCameras(QDomDocument& document, Collada& collada)
{
  QDomElement libraryCamerasElement = document.elementsByTagName("library_cameras").at(0).toElement();
  QDomNodeList cameraElements = libraryCamerasElement.elementsByTagName("camera");

  for (int i = 0; i < cameraElements.size(); i++) {
    QDomElement cameraElement = cameraElements.at(i).toElement();
    parseColladaLibraryCamera(cameraElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryLights(QDomDocument& document, Collada& collada)
{
  QDomElement libraryLightsElement = document.elementsByTagName("library_lights").at(0).toElement();
  QDomNodeList lightElements = libraryLightsElement.elementsByTagName("light");

  for (int i = 0; i < lightElements.size(); i++) {
    QDomElement lightElement = lightElements.at(i).toElement();
    parseColladaLibraryLight(lightElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryImages(QDomDocument& document, QCollada::Collada& collada)
{
  QDomElement libraryImagesElement = document.elementsByTagName("library_images").at(0).toElement();
  QDomNodeList imageElements = libraryImagesElement.elementsByTagName("image");

  for (int i = 0; i < imageElements.size(); i++) {
    QDomElement imageElement = imageElements.at(i).toElement();
    parseColladaLibraryImage(imageElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryEffects(QDomDocument& document, Collada& collada)
{
  QDomElement libraryEffectsElement = document.elementsByTagName("library_effects").at(0).toElement();
  QDomNodeList effectElements = libraryEffectsElement.elementsByTagName("effect");

  for (int i = 0; i < effectElements.size(); i++) {
    QDomElement effectElement = effectElements.at(i).toElement();
    parseColladaLibraryEffect(effectElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryMaterials(QDomDocument& document, Collada& collada)
{
  QDomElement libraryMaterialsElement = document.elementsByTagName("library_materials").at(0).toElement();
  QDomNodeList materialElements = libraryMaterialsElement.elementsByTagName("material");

  for (int i = 0; i < materialElements.size(); i++) {
    QDomElement materialElement = materialElements.at(i).toElement();
    parseColladaLibraryMaterial(materialElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryGeometries(QDomDocument& document, Collada& collada)
{
  QDomElement libraryGeometriesElement = document.elementsByTagName("library_geometries").at(0).toElement();
  QDomNodeList geometryElements = libraryGeometriesElement.elementsByTagName("geometry");

  for (int i = 0; i < geometryElements.size(); i++) {
    QDomElement geometryElement = geometryElements.at(i).toElement();
    parseColladaLibraryGeometry(geometryElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryAnimations(QDomDocument& document, QCollada::Collada& collada)
{
  QDomElement libraryAnimationsElement = document.elementsByTagName("library_animations").at(0).toElement();
  QDomNodeList animationElements = libraryAnimationsElement.elementsByTagName("animation");

  for (int i = 0; i < animationElements.size(); i++) {
    QDomElement animationElement = animationElements.at(i).toElement();
    parseColladaLibraryAnimation(animationElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryAnimationClips(QDomDocument& document, QCollada::Collada& collada)
{
  QDomNodeList libraryAnimationClipsNodes = document.elementsByTagName("library_animation_clips");

  if (!libraryAnimationClipsNodes.isEmpty()) {
    QDomElement libraryAnimationClipsElement = libraryAnimationClipsNodes.at(0).toElement();
    QDomNodeList animationClipElements = libraryAnimationClipsElement.elementsByTagName("animation_clip");

    for (int i = 0; i < animationClipElements.size(); i++) {
      QDomElement animationClipElement = animationClipElements.at(i).toElement();
      parseColladaLibraryAnimationClip(animationClipElement, collada);
    }
  }
}

void QCollada::Collada::parseColladaLibraryControllers(QDomDocument& document, QCollada::Collada& collada)
{
  QDomElement libraryControllersElement = document.elementsByTagName("library_controllers").at(0).toElement();
  QDomNodeList controllerElements = libraryControllersElement.elementsByTagName("controller");

  for (int i = 0; i < controllerElements.size(); i++) {
    QDomElement controllerElement = controllerElements.at(i).toElement();
    parseColladaLibraryController(controllerElement, collada);
  }
}

void QCollada::Collada::parseColladaLibraryVisualScenes(QDomDocument& document, Collada& collada)
{
  QDomElement libraryVisualScenesElement = document.elementsByTagName("library_visual_scenes").at(0).toElement();
  QDomNodeList visualSceneElements = libraryVisualScenesElement.elementsByTagName("visual_scene");

  for (int i = 0; i < visualSceneElements.size(); i++) {
    QDomElement visualSceneElement = visualSceneElements.at(i).toElement();
    parseColladaLibraryVisualScene(visualSceneElement, collada);
  }
}

void QCollada::Collada::parseColladaScene(QDomDocument& document, Collada& collada)
{
  QDomElement sceneElement = document.elementsByTagName("scene").at(0).toElement();
  QDomElement instanceVisualSceneElement = sceneElement.elementsByTagName("instance_visual_scene").at(0).toElement();
  InstanceVisualScene instanceVisualScene(instanceVisualSceneElement.attribute("url"));
  collada._scene = new Scene(instanceVisualScene);
}

void QCollada::Collada::parseColladaLibraryCamera(QDomElement& cameraElement, Collada& collada)
{
  QString id = cameraElement.attribute("id");

  if (cameraElement.elementsByTagName("perspective").size() > 0) {
    float xfov = cameraElement.elementsByTagName("xfov").at(0).toElement().text().trimmed().toFloat();
    float aspect = cameraElement.elementsByTagName("aspect_ratio").at(0).toElement().text().trimmed().toFloat();
    float znear = cameraElement.elementsByTagName("znear").at(0).toElement().text().trimmed().toFloat();
    float zfar = cameraElement.elementsByTagName("zfar").at(0).toElement().text().trimmed().toFloat();

    PerspectiveCamera* camera = new PerspectiveCamera(xfov, aspect, znear, zfar);
    collada.addCamera(id, camera);
  }
}

void QCollada::Collada::parseColladaLibraryLight(QDomElement& lightElement, Collada& collada)
{
  QString id = lightElement.attribute("id");

  if (lightElement.elementsByTagName("point").size() > 0) {
    QStringList colorComponents = lightElement.elementsByTagName("color").at(0).toElement().text().trimmed().split(QRegularExpression("\\s+"));
    QVector3D color;
    color.setX(colorComponents.at(0).toFloat());
    color.setY(colorComponents.at(1).toFloat());
    color.setZ(colorComponents.at(2).toFloat());

    float constantAttentuation = lightElement.elementsByTagName("constant_attenuation").at(0).toElement().text().trimmed().toFloat();
    float linearAttentuation = lightElement.elementsByTagName("linear_attenuation").at(0).toElement().text().trimmed().toFloat();
    float quadraticAttentuation = lightElement.elementsByTagName("quadratic_attenuation").at(0).toElement().text().trimmed().toFloat();

    Light* light = new PointLight(color, constantAttentuation, linearAttentuation, quadraticAttentuation);

    collada.addLight(id, light);
  }
}

void QCollada::Collada::parseColladaLibraryImage(QDomElement& imageElement, QCollada::Collada& collada)
{
  QString id = imageElement.attribute("id");

  QDomElement initFromElement = imageElement.elementsByTagName("init_from").at(0).toElement();

  Image* image = new Image(initFromElement.text().trimmed());

  collada.addImage(id, image);
}

void QCollada::Collada::parseColladaLibraryEffect(QDomElement& effectElement, Collada& collada)
{
  QString id = effectElement.attribute("id");

  QDomElement emissionElement = effectElement.elementsByTagName("emission").at(0).toElement();
  QDomElement ambientElement = effectElement.elementsByTagName("ambient").at(0).toElement();

  QStringList emissionColorComponents = emissionElement.elementsByTagName("color").at(0).toElement().text().trimmed().split(QRegularExpression("\\s+"));
  QStringList ambientColorComponents = ambientElement.elementsByTagName("color").at(0).toElement().text().trimmed().split(QRegularExpression("\\s+"));

  QColor emissionColor(
      emissionColorComponents[0].toFloat() * 255,
      emissionColorComponents[1].toFloat() * 255,
      emissionColorComponents[2].toFloat() * 255,
      emissionColorComponents[3].toFloat() * 255);
  QColor ambientColor(
      ambientColorComponents[0].toFloat() * 255,
      ambientColorComponents[1].toFloat() * 255,
      ambientColorComponents[2].toFloat() * 255,
      ambientColorComponents[3].toFloat() * 255);

  QColor specularColor;
  QDomNodeList specularElements = effectElement.elementsByTagName("specular");
  if (!specularElements.isEmpty()) {
      QDomElement specularElement = specularElements.at(0).toElement();
      QStringList specularColorComponents = specularElement.elementsByTagName("color").at(0).toElement().text().trimmed().split(QRegularExpression("\\s+"));
      specularColor = QColor(
          specularColorComponents[0].toFloat() * 255,
          specularColorComponents[1].toFloat() * 255,
          specularColorComponents[2].toFloat() * 255,
          specularColorComponents[3].toFloat() * 255);
  }

  float shininess = 0.0f;
  QDomNodeList shininessElements = effectElement.elementsByTagName("shininess");
  if (!shininessElements.isEmpty()) {
      QDomElement shininessElement = shininessElements.at(0).toElement();
      shininess = shininessElement.text().trimmed().toFloat();
  }

  QDomElement diffuseElement = effectElement.elementsByTagName("diffuse").at(0).toElement();
  QColor diffuseColor;

  Effect* effect;
  QDomNodeList textureElements = diffuseElement.elementsByTagName("texture");
  if (textureElements.isEmpty()) {
    QStringList diffuseColorComponents = diffuseElement.elementsByTagName("color").at(0).toElement().text().trimmed().split(QRegularExpression("\\s+"));
    diffuseColor = QColor(
        diffuseColorComponents[0].toFloat() * 255,
        diffuseColorComponents[1].toFloat() * 255,
        diffuseColorComponents[2].toFloat() * 255,
        diffuseColorComponents[3].toFloat() * 255);

    Phong phong(emissionColor, ambientColor, diffuseColor, specularColor, shininess);
    effect = new Effect(phong);
  } else {
    QDomNodeList newparamNodes = effectElement.elementsByTagName("newparam");

    QString surfaceSid;
    for (int i = 0; i < newparamNodes.length(); i++) {
      QDomElement newparamNode = newparamNodes.at(i).toElement();
      if (newparamNode.attribute("sid") == textureElements.at(0).toElement().attribute("texture")) {
        surfaceSid = newparamNode.text().trimmed();
        break;
      }
    }

    QString imageId;
    for (int i = 0; i < newparamNodes.length(); i++) {
      QDomElement newparamNode = newparamNodes.at(i).toElement();
      if (newparamNode.attribute("sid") == surfaceSid) {
        imageId = newparamNode.text().trimmed();
        break;
      }
    }

    Sampler2D sampler2D(imageId);

    Phong phong(emissionColor, ambientColor, diffuseColor, specularColor, shininess);
    effect = new Effect(phong, sampler2D);
  }

  collada.addEffect(id, effect);
}

void QCollada::Collada::parseColladaLibraryMaterial(QDomElement& materialElement, Collada& collada)
{
  QString id = materialElement.attribute("id");
  QString name = materialElement.attribute("name");

  QDomElement instanceEffectElement = materialElement.elementsByTagName("instance_effect").at(0).toElement();
  InstanceEffect instanceEffect(instanceEffectElement.attribute("url"));

  Material* material = new Material(name, instanceEffect);

  collada.addMaterial(id, material);
}

void QCollada::Collada::parseColladaLibraryGeometry(QDomElement& geometryElement, Collada& collada)
{
  QString id = geometryElement.attribute("id");
  QDomElement meshElement = geometryElement.elementsByTagName("mesh").at(0).toElement();
  Mesh mesh = parseColladaLibraryGeometryMesh(meshElement);
  Geometry* geometry = new Geometry(mesh);

  collada.addGeometry(id, geometry);
}

QCollada::Mesh QCollada::Collada::parseColladaLibraryGeometryMesh(QDomElement& meshElement)
{
  QDomNodeList sourceElements = meshElement.elementsByTagName("source");

  QMap<QString, Source*> sources;
  for (int i = 0; i < sourceElements.size(); i++) {
    QDomElement sourceElement = sourceElements.at(i).toElement();
    Source* source = parseColladaLibraryGeometryMeshSource(sourceElement);
    sources.insert(sourceElement.attribute("id"), source);
  }

  QDomElement verticesElement = meshElement.elementsByTagName("vertices").at(0).toElement();
  Vertices vertices = parseColladaLibraryGeometryMeshVertices(verticesElement);

  QList<Triangles> triangles;
  QDomNodeList trianglesElements = meshElement.elementsByTagName("triangles");
  for (int i = 0; i < trianglesElements.size(); i++) {
    QDomElement trianglesElement = trianglesElements.at(i).toElement();
    triangles.append( parseColladaLibraryGeometryMeshTriangles(trianglesElement) );
  }

  return Mesh(sources, vertices, triangles);
}

QCollada::Source* QCollada::Collada::parseColladaLibraryGeometryMeshSource(QDomElement& sourceElement)
{
  QDomElement floatArrayElement = sourceElement.elementsByTagName("float_array").at(0).toElement();
  int floatCount = floatArrayElement.attribute("count").toInt();
  QList<float> data;
  QStringList dataComponents = floatArrayElement.text().trimmed().split(QRegularExpression("\\s+"));
  for (int i = 0; i < floatCount; i++) {
    data.append(dataComponents[i].toFloat());
  }

  Accessor accessor;

  QDomElement accessorElement = sourceElement.elementsByTagName("accessor").at(0).toElement();
  QDomNodeList accessorParamElements = accessorElement.elementsByTagName("param");

  for (int i = 0; i < accessorParamElements.size(); i++) {
    QDomElement paramElement = accessorParamElements.at(i).toElement();
    Accessor::Param param;
    param.name = paramElement.attribute("name");
    if (paramElement.attribute("type") == "float") {
      param.type = Accessor::Param::Type::FLOAT;
    }
    accessor.addParam(param);
  }

  accessor.setCount(accessorElement.attribute("count").toInt());
  accessor.setStride(accessorElement.attribute("stride").toInt());

  return new FloatSource(data, floatCount, accessor);
}

QCollada::Vertices QCollada::Collada::parseColladaLibraryGeometryMeshVertices(QDomElement& verticesElement)
{
  Vertices vertices;

  QDomNodeList inputElements = verticesElement.elementsByTagName("input");

  for (int i = 0; i < inputElements.size(); i++) {
    QDomElement inputElement = inputElements.at(i).toElement();

    Vertices::Semantic semantic = Vertices::Semantic::POSITION;
    if (inputElement.attribute("semantic") == "POSITION") {
      semantic = Vertices::Semantic::POSITION;
    }
    vertices.addInput(semantic, inputElement.attribute("source"));
  }

  return vertices;
}

QCollada::Triangles QCollada::Collada::parseColladaLibraryGeometryMeshTriangles(QDomElement& trianglesElement)
{
  QDomNodeList inputElements = trianglesElement.elementsByTagName("input");

  QMap<QCollada::Triangles::Semantic, QPair<QString, int>> inputs;
  for (int i = 0; i < inputElements.size(); i++) {
    QDomElement inputElement = inputElements.at(i).toElement();

    Triangles::Semantic semantic = Triangles::Semantic::VERTEX;
    if (inputElement.attribute("semantic") == "VERTEX") {
      semantic = Triangles::Semantic::VERTEX;
    } else if (inputElement.attribute("semantic") == "NORMAL") {
      semantic = Triangles::Semantic::NORMAL;
    } else if (inputElement.attribute("semantic") == "TEXCOORD") {
      semantic = Triangles::Semantic::TEXCOORD;
    } else if (inputElement.attribute("semantic") == "COLOR") {
        semantic = Triangles::Semantic::COLOR;
      }

    inputs.insert(semantic, QPair<QString, int>(inputElement.attribute("source"), inputElement.attribute("offset").toInt()));
  }

  QDomElement pElement = trianglesElement.elementsByTagName("p").at(0).toElement();
  QStringList pElementComponents = pElement.text().trimmed().split(QRegularExpression("\\s+"));
  QList<int> data;
  std::transform(pElementComponents.begin(), pElementComponents.end(), std::back_inserter(data), [](const QString& str){ return str.toInt(); });

  return Triangles(trianglesElement.attribute("count").toInt(), trianglesElement.attribute("material"), inputs, data);
}

void QCollada::Collada::parseColladaLibraryAnimation(QDomElement& animationElement, QCollada::Collada& collada)
{
  QString id = animationElement.attribute("id");
  QDomNodeList sourceElements = animationElement.elementsByTagName("source");

  QMap<QString, Source*> sources;
  for (int i = 0; i < sourceElements.size(); i++) {
    QDomElement sourceElement = sourceElements.at(i).toElement();
    Source* source = parseColladaLibraryAnimationSource(sourceElement);
    sources.insert(sourceElement.attribute("id"), source);
  }

  QDomElement samplerElement = animationElement.elementsByTagName("sampler").at(0).toElement();
  Sampler sampler = parseColladaLibraryAnimationSampler(samplerElement);

  QDomElement channelElement = animationElement.elementsByTagName("channel").at(0).toElement();
  Channel channel = parseColladaLibrarayAnimationChannel(channelElement);

  Animation* animation = new Animation(sources, sampler, channel);
  collada.addAnimation(id, animation);
}

void QCollada::Collada::parseColladaLibraryAnimationClip(QDomElement& animationClipElement, QCollada::Collada& collada)
{
  QString id = animationClipElement.attribute("id");
  QString name = animationClipElement.attribute("name");
  QDomNodeList instanceAnimationElements = animationClipElement.elementsByTagName("instance_animation");

  QList<InstanceAnimation> instanceAnimations;
  for (int i = 0; i < instanceAnimationElements.size(); i++) {
    QDomElement instanceAnimationElement = instanceAnimationElements.at(i).toElement();

    instanceAnimations.append(InstanceAnimation(instanceAnimationElement.attribute("url")));
  }

  AnimationClip* animationClip = new AnimationClip(name, instanceAnimations);
  collada.addAnimationClip(id, animationClip);
}

QCollada::Source* QCollada::Collada::parseColladaLibraryAnimationSource(QDomElement& sourceElement)
{
  Accessor accessor;

  QDomElement accessorElement = sourceElement.elementsByTagName("accessor").at(0).toElement();
  QDomNodeList accessorParamElements = accessorElement.elementsByTagName("param");

  for (int i = 0; i < accessorParamElements.size(); i++) {
    QDomElement paramElement = accessorParamElements.at(i).toElement();
    Accessor::Param param;
    param.name = paramElement.attribute("name");
    if (paramElement.attribute("type") == "float") {
      param.type = Accessor::Param::Type::FLOAT;
    } else if (paramElement.attribute("type") == "float4x4") {
      param.type = Accessor::Param::Type::FLOAT4X4;
    } else if (paramElement.attribute("type") == "name") {
      param.type = Accessor::Param::Type::NAME;
    }
    accessor.addParam(param);
  }

  accessor.setCount(accessorElement.attribute("count").toInt());
  accessor.setStride(accessorElement.attribute("stride").toInt());

  QDomNodeList floatArrayElements = sourceElement.elementsByTagName("float_array");
  if (floatArrayElements.size() > 0) {
    QDomElement floatArrayElement = floatArrayElements.at(0).toElement();
    int count = floatArrayElement.attribute("count").toInt();
    QList<float> data;
    QStringList dataComponents = floatArrayElement.text().trimmed().split(QRegularExpression("\\s+"));
    for (int i = 0; i < count; i++) {
      data.append(dataComponents[i].toFloat());
    }

    return new FloatSource(data, count, accessor);
  } else {
    QDomElement nameArrayElement = sourceElement.elementsByTagName("Name_array").at(0).toElement();
    int count = nameArrayElement.attribute("count").toInt();
    QStringList dataComponents = nameArrayElement.text().trimmed().split(QRegularExpression("\\s+"));

    return new NameSource(dataComponents, count, accessor);
  }
}

QCollada::Sampler QCollada::Collada::parseColladaLibraryAnimationSampler(QDomElement& samplerElement)
{
  QDomNodeList inputElements = samplerElement.elementsByTagName("input");

  QMap<Sampler::Semantic, QString> inputs;
  for (int i = 0; i < inputElements.size(); i++) {
    QDomElement inputElement = inputElements.at(i).toElement();
    Sampler::Semantic semantic = Sampler::Semantic::INPUT;
    if (inputElement.attribute("semantic") == "INPUT") {
      semantic = Sampler::Semantic::INPUT;
    } else if (inputElement.attribute("semantic") == "OUTPUT") {
      semantic = Sampler::Semantic::OUTPUT;
    } else if (inputElement.attribute("semantic") == "INTERPOLATION") {
      semantic = Sampler::Semantic::INTERPOLATION;
    }

    inputs.insert(semantic, inputElement.attribute("source"));
  }

  return Sampler(inputs);
}

QCollada::Channel QCollada::Collada::parseColladaLibrarayAnimationChannel(QDomElement& channelElement)
{
  return Channel(channelElement.attribute("source"), channelElement.attribute("target"));
}

void QCollada::Collada::parseColladaLibraryController(QDomElement& controllerElement, QCollada::Collada& collada)
{
  QDomElement skinElement = controllerElement.elementsByTagName("skin").at(0).toElement();
  Skin skin = parseColladaLibraryControllerSkin(skinElement);

  QCollada::Controller* controller = new QCollada::Controller(skin);

  collada.addController(controllerElement.attribute("id"), controller);
}

QCollada::Skin QCollada::Collada::parseColladaLibraryControllerSkin(QDomElement& skinElement)
{
  QDomElement bindShapeMatrixElement = skinElement.elementsByTagName("bind_shape_matrix").at(0).toElement();
  QStringList bindShapeMatrixElementComponents = bindShapeMatrixElement.text().trimmed().split(QRegularExpression("\\s+"));
  QMatrix4x4 bindShapeMatrix;
  for (int i = 0; i < 16; i++) {
    QVector4D row = bindShapeMatrix.row(i/4);
    switch (i % 4) {
      case 0:
        row.setX(bindShapeMatrixElementComponents.at(i).toFloat());
        break;
      case 1:
        row.setY(bindShapeMatrixElementComponents.at(i).toFloat());
        break;
      case 2:
        row.setZ(bindShapeMatrixElementComponents.at(i).toFloat());
        break;
      case 3:
        row.setW(bindShapeMatrixElementComponents.at(i).toFloat());
        break;
    }
    bindShapeMatrix.setRow(i/4, row);
  }

  QDomNodeList sourceElements = skinElement.elementsByTagName("source");

  QMap<QString, Source*> sources;
  for (int i = 0; i < sourceElements.size(); i++) {
    QDomElement sourceElement = sourceElements.at(i).toElement();
    Source* source = parseColladaLibraryControllerSkinSource(sourceElement);
    sources.insert(sourceElement.attribute("id"), source);
  }

  QDomElement jointsElement = skinElement.elementsByTagName("joints").at(0).toElement();
  Joints joints = parseColladaLibraryControllerSkinJoints(jointsElement);

  QDomElement vertexWeightsElement = skinElement.elementsByTagName("vertex_weights").at(0).toElement();
  VertexWeights vertexWeights = parseColladaLibraryControllerSkinVertexWeights(vertexWeightsElement);

  return Skin(skinElement.attribute("source"), bindShapeMatrix, sources, joints, vertexWeights);
}

QCollada::Source* QCollada::Collada::parseColladaLibraryControllerSkinSource(QDomElement& sourceElement)
{

  Accessor accessor;

  QDomElement accessorElement = sourceElement.elementsByTagName("accessor").at(0).toElement();
  QDomNodeList accessorParamElements = accessorElement.elementsByTagName("param");

  for (int i = 0; i < accessorParamElements.size(); i++) {
    QDomElement paramElement = accessorParamElements.at(i).toElement();
    Accessor::Param param;
    param.name = paramElement.attribute("name");
    if (paramElement.attribute("type") == "float") {
      param.type = Accessor::Param::Type::FLOAT;
    } else if (paramElement.attribute("type") == "float4x4") {
      param.type = Accessor::Param::Type::FLOAT4X4;
    } else if (paramElement.attribute("type") == "name") {
      param.type = Accessor::Param::Type::NAME;
    }
    accessor.addParam(param);
  }

  accessor.setCount(accessorElement.attribute("count").toInt());
  accessor.setStride(accessorElement.attribute("stride").toInt());

  QDomNodeList floatArrayElements = sourceElement.elementsByTagName("float_array");
  if (floatArrayElements.size() > 0) {
    QDomElement floatArrayElement = floatArrayElements.at(0).toElement();
    int count = floatArrayElement.attribute("count").toInt();
    QList<float> data;
    QStringList dataComponents = floatArrayElement.text().trimmed().split(QRegularExpression("\\s+"));
    for (int i = 0; i < count; i++) {
      data.append(dataComponents[i].toFloat());
    }

    return new FloatSource(data, count, accessor);
  } else {
    QDomElement nameArrayElement = sourceElement.elementsByTagName("Name_array").at(0).toElement();
    int count = nameArrayElement.attribute("count").toInt();
    QStringList dataComponents = nameArrayElement.text().trimmed().split(QRegularExpression("\\s+"));

    return new NameSource(dataComponents, count, accessor);
  }
}

QCollada::Joints QCollada::Collada::parseColladaLibraryControllerSkinJoints(QDomElement& jointsElement)
{
  Joints joints;

  QDomNodeList inputElements = jointsElement.elementsByTagName("input");

  for (int i = 0; i < inputElements.size(); i++) {
    QDomElement inputElement = inputElements.at(i).toElement();

    Joints::Semantic semantic = Joints::Semantic::JOINT;
    if (inputElement.attribute("semantic") == "JOINT") {
      semantic = Joints::Semantic::JOINT;
    } else if (inputElement.attribute("semantic") == "INV_BIND_MATRIX") {
      semantic = Joints::Semantic::INV_BIND_MATRIX;
    }

    joints.addInput(semantic, inputElement.attribute("source"));
  }

  return joints;

}

QCollada::VertexWeights QCollada::Collada::parseColladaLibraryControllerSkinVertexWeights(QDomElement& vertexWeightsElement)
{
  QDomNodeList inputElements = vertexWeightsElement.elementsByTagName("input");

  QMap<QCollada::VertexWeights::Semantic, QPair<QString, int>> inputs;
  for (int i = 0; i < inputElements.size(); i++) {
    QDomElement inputElement = inputElements.at(i).toElement();

    QCollada::VertexWeights::Semantic semantic = QCollada::VertexWeights::Semantic::JOINT;
    if (inputElement.attribute("semantic") == "JOINT") {
      semantic = QCollada::VertexWeights::Semantic::JOINT;
    } else if (inputElement.attribute("semantic") == "WEIGHT") {
      semantic = QCollada::VertexWeights::Semantic::WEIGHT;
    }

    inputs.insert(semantic, QPair<QString, int>(inputElement.attribute("source"), inputElement.attribute("offset").toInt()));
  }

  QDomElement vcountElement = vertexWeightsElement.elementsByTagName("vcount").at(0).toElement();
  QStringList vcountElementComponents = vcountElement.text().trimmed().split(QRegularExpression("\\s+"));
  QList<int> vcountData;
  std::transform(vcountElementComponents.begin(), vcountElementComponents.end(), std::back_inserter(vcountData), [](const QString& str){ return str.toInt(); });

  QDomElement vElement = vertexWeightsElement.elementsByTagName("v").at(0).toElement();
  QStringList vElementComponents = vElement.text().trimmed().split(QRegularExpression("\\s+"));
  QList<int> vData;
  std::transform(vElementComponents.begin(), vElementComponents.end(), std::back_inserter(vData), [](const QString& str){ return str.toInt(); });

  return VertexWeights(vertexWeightsElement.attribute("count").toInt(), vcountData, vData, inputs);

}

void QCollada::Collada::parseColladaLibraryVisualScene(QDomElement& visualSceneElement, Collada& collada)
{
  QString id = visualSceneElement.attribute("id");

  VisualScene* visualScene = new VisualScene;

  QList<QDomElement> childNodeElements = directDescendentsByTagName(visualSceneElement, "node");
  for (int i = 0; i < childNodeElements.size(); i++) {
    QDomElement childElement = childNodeElements.at(i);
    Node* node = parseColladaLibraryVisualSceneNode(childElement);
    visualScene->root()->addChild(node);
  }

  collada.addVisualScene(id, visualScene);
}

QCollada::Node* QCollada::Collada::parseColladaLibraryVisualSceneNode(QDomElement& nodeElement)
{
  QMatrix4x4 matrix;
  QList<QDomElement> matrixElements = directDescendentsByTagName(nodeElement, "matrix");
  if (!matrixElements.isEmpty()) {
    QDomElement matrixElement = matrixElements.at(0).toElement();
    QStringList matrixElementComponents = matrixElement.text().trimmed().split(QRegularExpression("\\s+"));

    for (int i = 0; i < 16; i += 4) {
      QVector4D row;
      row.setX(matrixElementComponents[i+0].toFloat());
      row.setY(matrixElementComponents[i+1].toFloat());
      row.setZ(matrixElementComponents[i+2].toFloat());
      row.setW(matrixElementComponents[i+3].toFloat());
      matrix.setRow(i / 4, row);
    }
  }

  NodeItem* nodeItem = nullptr;
  QDomElement instanceElement;
  QList<QDomElement> instanceCameraElements = directDescendentsByTagName(nodeElement, "instance_camera");
  if (!instanceCameraElements.isEmpty()) {
    instanceElement = instanceCameraElements.at(0);
    nodeItem = new InstanceCamera(instanceElement.attribute("url"));
  }
  QList<QDomElement> instanceLightElements = directDescendentsByTagName(nodeElement, "instance_light");
  if (!instanceLightElements.isEmpty()) {
    instanceElement = instanceLightElements.at(0);
    nodeItem = new InstanceLight(instanceElement.attribute("url"));
  }
  QList<QDomElement> instanceGeometryElements = directDescendentsByTagName(nodeElement, "instance_geometry");
  if (!instanceGeometryElements.isEmpty()) {
    instanceElement = instanceGeometryElements.at(0);

    QList<InstanceMaterial> instanceMaterials;
    QDomNodeList instanceMaterialElements = instanceElement.elementsByTagName("instance_material");
    for (int i = 0; i < instanceMaterialElements.size(); i++) {
      QDomElement instanceMaterialElement = instanceMaterialElements.at(i).toElement();
      InstanceMaterial instanceMaterial(instanceMaterialElement.attribute("symbol"), instanceMaterialElement.attribute("target"));
      instanceMaterials.append(instanceMaterial);
    }
    nodeItem = new InstanceGeometry(instanceElement.attribute("url"), instanceMaterials);
  }
  QList<QDomElement> instanceControllerElements = directDescendentsByTagName(nodeElement, "instance_controller");
  if (!instanceControllerElements.isEmpty()) {
    instanceElement = instanceControllerElements.at(0);
    QDomElement skeletonElement = instanceElement.elementsByTagName("skeleton").at(0).toElement();

    QList<InstanceMaterial> instanceMaterials;
    QDomNodeList instanceMaterialElements = instanceElement.elementsByTagName("instance_material");
    for (int i = 0; i < instanceMaterialElements.size(); i++) {
      QDomElement instanceMaterialElement = instanceMaterialElements.at(i).toElement();
      InstanceMaterial instanceMaterial(instanceMaterialElement.attribute("symbol"), instanceMaterialElement.attribute("target"));
      instanceMaterials.append(instanceMaterial);
    }
    nodeItem = new InstanceController(instanceElement.attribute("url"), skeletonElement.text().trimmed(), instanceMaterials);
  }


  Node::Type type = Node::Type::NODE;
  if (nodeElement.attribute("type") == "NODE") {
    type = Node::Type::NODE;
  } else if (nodeElement.attribute("type") == "JOINT") {
    type = Node::Type::JOINT;
  }
  Node* node = new Node(nodeElement.attribute("id"), nodeElement.attribute("sid"), type, nodeItem, matrix);

  QList<QDomElement> childNodeElements = directDescendentsByTagName(nodeElement, "node");
  for (int i = 0; i < childNodeElements.size(); i++) {
    QDomElement childNodeElement = childNodeElements.at(i);
    node->addChild(parseColladaLibraryVisualSceneNode(childNodeElement));
  }

  return node;
}

QList<QDomElement> QCollada::Collada::directDescendentsByTagName(QDomElement& parent, const QString& tagName)
{
  QList<QDomElement> elements;

  for (int i = 0; i < parent.childNodes().size(); i++) {
    QDomElement childElement = parent.childNodes().at(i).toElement();
    if (childElement.tagName() == tagName)
      elements.append(childElement);
  }

  return elements;
}

void QCollada::Collada::writeCollada(const Collada &collada, QDomDocument &document) {
  QDomProcessingInstruction xmlDecl = document.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
  document.appendChild(xmlDecl);

  QDomElement root = document.createElementNS("http://www.collada.org/2005/11/COLLADASchema", "COLLADA");
  root.setAttribute("version", "1.4.1");
  document.appendChild(root);

  writeColladaLibraryCameras(collada, document);
  writeColladaLibraryLights(collada, document);
  writeColladaLibraryImages(collada, document);
  writeColladaLibraryEffects(collada, document);
  writeColladaLibraryMaterials(collada, document);
  writeColladaLibraryGeometries(collada, document);
  writeColladaLibraryAnimations(collada, document);
  writeColladaLibraryAnimationClips(collada, document);
  writeColladaLibraryControllers(collada, document);
  writeColladaLibraryVisualScenes(collada, document);
  if (collada.scene() != nullptr) {
    writeColladaScene(collada, document);
  }
}

void QCollada::Collada::writeColladaLibraryCameras(const Collada &collada, QDomDocument &document) {
  QDomElement libraryCameras = document.createElement("library_cameras");
  document.documentElement().appendChild(libraryCameras);

  for (int i = 0; i < collada.cameras().size(); i++) {
    const Camera* camera = collada.cameras().values().at(i);
    writeColladaLibraryCamera(*camera, document, collada.cameras().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryCamera(const Camera &camera, QDomDocument &document, const QString& id) {
  QDomElement root = document.documentElement();

  QDomElement libraryCameras = document.elementsByTagName("library_cameras").at(0).toElement();

  QDomElement cameraElement = document.createElement("camera");
  cameraElement.setAttribute("id", id);

  const PerspectiveCamera& perspectiveCamera = dynamic_cast<const PerspectiveCamera&>(camera);

  QDomElement perspectiveElement = document.createElement("perspective");

  QDomElement xfovElement = document.createElement("xfov");
  QDomText xfovText = document.createTextNode(QString::number(perspectiveCamera.xfov(), 'g', 9));
  xfovElement.appendChild(xfovText);

  QDomElement aspectElement = document.createElement("aspect_ratio");
  QDomText aspectText = document.createTextNode(QString::number(perspectiveCamera.aspect(), 'g', 9));
  aspectElement.appendChild(aspectText);

  QDomElement znearElement = document.createElement("znear");
  QDomText znearText = document.createTextNode(QString::number(perspectiveCamera.znear(), 'g', 9));
  znearElement.appendChild(znearText);

  QDomElement zfarElement = document.createElement("zfar");
  QDomText zfarText = document.createTextNode(QString::number(perspectiveCamera.zfar(), 'g', 9));
  zfarElement.appendChild(zfarText);

  perspectiveElement.appendChild(xfovElement);
  perspectiveElement.appendChild(aspectElement);
  perspectiveElement.appendChild(znearElement);
  perspectiveElement.appendChild(zfarElement);

  cameraElement.appendChild(perspectiveElement);

  libraryCameras.appendChild(cameraElement);
}

void QCollada::Collada::writeColladaLibraryLights(const Collada &collada, QDomDocument &document) {
  QDomElement libraryLights = document.createElement("library_lights");
  document.documentElement().appendChild(libraryLights);

  for (int i = 0; i < collada.lights().size(); i++) {
    const Light* light = collada.lights().values().at(i);
    writeColladaLibraryLight(*light, document, collada.lights().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryLight(const Light &light, QDomDocument &document, const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryLights = document.elementsByTagName("library_lights").at(0).toElement();

  QDomElement lightElement = document.createElement("light");
  lightElement.setAttribute("id", id);

  const PointLight& pointLight = dynamic_cast<const PointLight&>(light);

  QDomElement pointElement = document.createElement("point");

  QDomElement colorElement = document.createElement("color");
  QDomText colorText = document.createTextNode(QString("%1 %2 %3")
    .arg(pointLight.color().x(), 0, 'g', 9)
    .arg(pointLight.color().y(), 0, 'g', 9)
    .arg(pointLight.color().z(), 0, 'g', 9));
  colorElement.appendChild(colorText);

  QDomElement constantAttenuationElement = document.createElement("constant_attenuation");
  QDomText constantAttenuationText = document.createTextNode(QString::number(pointLight.constantAttenuation(), 'g', 9));
  constantAttenuationElement.appendChild(constantAttenuationText);

  QDomElement linearAttenuationElement = document.createElement("linear_attenuation");
  QDomText linearAttenuationText = document.createTextNode(QString::number(pointLight.linearAttenuation(), 'g', 9));
  linearAttenuationElement.appendChild(linearAttenuationText);

  QDomElement quadraticAttenuationElement = document.createElement("quadratic_attenuation");
  QDomText quadraticAttenuationText = document.createTextNode(QString::number(pointLight.quadraticAttenuation(), 'g', 9));
  quadraticAttenuationElement.appendChild(quadraticAttenuationText);

  pointElement.appendChild(colorElement);
  pointElement.appendChild(constantAttenuationElement);
  pointElement.appendChild(linearAttenuationElement);
  pointElement.appendChild(quadraticAttenuationElement);

  lightElement.appendChild(pointElement);

  libraryLights.appendChild(lightElement);
}

void QCollada::Collada::writeColladaLibraryImages(const Collada &collada, QDomDocument &document) {
  QDomElement libraryImages = document.createElement("library_images");
  document.documentElement().appendChild(libraryImages);

  for (int i = 0; i < collada.images().size(); i++) {
    const Image* image = collada.images().values().at(i);
    writeColladaLibraryImage(*image, document, collada.images().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryImage(const Image &image, QDomDocument &document, const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryImages = document.elementsByTagName("library_images").at(0).toElement();

  QDomElement imageElement = document.createElement("image");
  imageElement.setAttribute("id", id);

  QDomElement initFromElement = document.createElement("init_from");
  QDomText initFromText = document.createTextNode(image.initFrom());
  initFromElement.appendChild(initFromText);

  imageElement.appendChild(initFromElement);

  libraryImages.appendChild(imageElement);
}

void QCollada::Collada::writeColladaLibraryEffects(const Collada &collada, QDomDocument &document) {
  QDomElement libraryEffects = document.createElement("library_effects");
  document.documentElement().appendChild(libraryEffects);

  for (int i = 0; i < collada.effects().size(); i++) {
    const Effect* effect = collada.effects().values().at(i);
    writeColladaLibraryEffect(*effect, document, collada.effects().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryEffect(const Effect &effect, QDomDocument &document, const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryEffects = document.elementsByTagName("library_effects").at(0).toElement();

  QDomElement effectElement = document.createElement("effect");
  effectElement.setAttribute("id", id);

  QDomElement profileElement = document.createElement("profile_COMMON");

  QDomElement techniqueElement = document.createElement("technique");
  techniqueElement.setAttribute("sid", "common");

  QDomElement phongElement = document.createElement("phong");

  QDomElement emissionElement = document.createElement("emission");
  QDomElement emissionColorElement = document.createElement("color");
  QDomText emissionColorText = document.createTextNode(QString("%1 %2 %3 %4")
    .arg(effect.phong().emission().redF(), 0, 'g', 9)
    .arg(effect.phong().emission().greenF(), 0, 'g', 9)
    .arg(effect.phong().emission().blueF(), 0, 'g', 9)
    .arg(effect.phong().emission().alphaF(), 0, 'g', 9));
  emissionColorElement.appendChild(emissionColorText);
  emissionElement.appendChild(emissionColorElement);

  QDomElement ambientElement = document.createElement("ambient");
  QDomElement ambientColorElement = document.createElement("color");
  QDomText ambientColorText = document.createTextNode(QString("%1 %2 %3 %4")
    .arg(effect.phong().ambient().redF(), 0, 'g', 9)
    .arg(effect.phong().ambient().greenF(), 0, 'g', 9)
    .arg(effect.phong().ambient().blueF(), 0, 'g', 9)
    .arg(effect.phong().ambient().alphaF(), 0, 'g', 9));
  ambientColorElement.appendChild(ambientColorText);
  ambientElement.appendChild(ambientColorElement);

  QDomElement specularElement = document.createElement("specular");
  QDomElement specularColorElement = document.createElement("color");
  QDomText specularColorText = document.createTextNode(QString("%1 %2 %3 %4")
    .arg(effect.phong().specular().redF(), 0, 'g', 9)
    .arg(effect.phong().specular().greenF(), 0, 'g', 9)
    .arg(effect.phong().specular().blueF(), 0, 'g', 9)
    .arg(effect.phong().specular().alphaF(), 0, 'g', 9));
  specularColorElement.appendChild(specularColorText);
  specularElement.appendChild(specularColorElement);

  QDomElement diffuseElement = document.createElement("diffuse");

  if (effect.sampler2D().has_value()) {
    QDomElement newparamElement2 = document.createElement("newparam");
    newparamElement2.setAttribute("sid", QString("%1-sampler").arg(effect.sampler2D().value().source()));
    QDomElement sampler2DElement = document.createElement("sampler2D");
    QDomElement sourceElement = document.createElement("source");
    QDomText sourceText = document.createTextNode(QString("%1-surface").arg(effect.sampler2D().value().source()));
    sourceElement.appendChild(sourceText);
    sampler2DElement.appendChild(sourceElement);
    newparamElement2.appendChild(sampler2DElement);

    QDomElement newparamElement1 = document.createElement("newparam");
    newparamElement1.setAttribute("sid", QString("%1-surface").arg(effect.sampler2D().value().source()));
    QDomElement surfaceElement = document.createElement("surface");
    surfaceElement.setAttribute("type", "2D");
    QDomElement initFromElement = document.createElement("init_from");
    QDomText initFromText = document.createTextNode(effect.sampler2D().value().source());
    initFromElement.appendChild(initFromText);
    surfaceElement.appendChild(initFromElement);
    newparamElement1.appendChild(surfaceElement);

    profileElement.appendChild(newparamElement1);
    profileElement.appendChild(newparamElement2);

    QDomElement textureElement = document.createElement("texture");
    textureElement.setAttribute("texture", QString("%1-sampler").arg(effect.sampler2D().value().source()));

    diffuseElement.appendChild(textureElement);
  } else {
    QDomElement diffuseColorElement = document.createElement("color");
    QDomText diffuseColorText = document.createTextNode(QString("%1 %2 %3 %4")
      .arg(effect.phong().diffuse().redF(), 0, 'g', 9)
      .arg(effect.phong().diffuse().greenF(), 0, 'g', 9)
      .arg(effect.phong().diffuse().blueF(), 0, 'g', 9)
      .arg(effect.phong().diffuse().alphaF(), 0, 'g', 9));
    diffuseColorElement.appendChild(diffuseColorText);

    diffuseElement.appendChild(diffuseColorElement);
  }

  QDomElement shininessElement = document.createElement("shininess");
  QDomElement floatElement = document.createElement("float");
  floatElement.setAttribute("sid", "shininess");
  QDomText floatText = document.createTextNode(QString::number(effect.phong().shininess(), 'g', 9));
  floatElement.appendChild(floatText);
  shininessElement.appendChild(floatElement);

  phongElement.appendChild(emissionElement);
  phongElement.appendChild(ambientElement);
  phongElement.appendChild(diffuseElement);
  phongElement.appendChild(specularElement);
  phongElement.appendChild(shininessElement);

  techniqueElement.appendChild(phongElement);
  profileElement.appendChild(techniqueElement);
  effectElement.appendChild(profileElement);

  libraryEffects.appendChild(effectElement);
}

void QCollada::Collada::writeColladaLibraryMaterials(const Collada &collada, QDomDocument &document) {
  QDomElement libraryMaterials = document.createElement("library_materials");
  document.documentElement().appendChild(libraryMaterials);

  for (int i = 0; i < collada.materials().size(); i++) {
    const Material* material = collada.materials().values().at(i);
    writeColladaLibraryMaterial(*material, document, collada.materials().keys().at(i));
  }
}

void QCollada::Collada::
writeColladaLibraryMaterial(const Material &material, QDomDocument &document, const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryMaterials = document.elementsByTagName("library_materials").at(0).toElement();

  QDomElement materialElement = document.createElement("material");
  materialElement.setAttribute("id", id);
  materialElement.setAttribute("name", material.name());

  QDomElement instanceEffectElement = document.createElement("instance_effect");
  instanceEffectElement.setAttribute("url", material.instanceEffect().url());

  materialElement.appendChild(instanceEffectElement);

  libraryMaterials.appendChild(materialElement);
}

void QCollada::Collada::writeColladaLibraryGeometries(const Collada &collada, QDomDocument &document) {
  QDomElement libraryGeometries = document.createElement("library_geometries");
  document.documentElement().appendChild(libraryGeometries);

  for (int i = 0; i < collada.geometries().size(); i++) {
    const Geometry* geometry = collada.geometries().values().at(i);
    writeColladaLibraryGeometry(*geometry, document, collada.geometries().keys().at(i));
  }
}

void QCollada::Collada::
writeColladaLibraryGeometry(const Geometry &geometry, QDomDocument &document, const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryGeometries = document.elementsByTagName("library_geometries").at(0).toElement();

  QDomElement geometryElement = document.createElement("geometry");
  geometryElement.setAttribute("id", id);
  geometryElement.setAttribute("name", id);

  QDomElement meshElement = writeColladaLibraryGeometryMesh(document, geometry.mesh(), id);
  geometryElement.appendChild(meshElement);

  libraryGeometries.appendChild(geometryElement);
}

QDomElement QCollada::Collada::writeColladaLibraryGeometryMesh(QDomDocument& document, const Mesh &mesh, const QString& geometryId) {
  QDomElement meshElement = document.createElement("mesh");

  for (int i = 0; i < mesh.sources().size(); i++) {
    QDomElement sourceElement = writeColladaLibraryGeometryMeshSource(document, mesh.getSource(QString("#%1").arg(mesh.sources().at(i))), mesh.sources().at(i));
    meshElement.appendChild(sourceElement);
  }

  QDomElement verticesElement = writeColladaLibraryGeometryMeshVertices(document, mesh.vertices(), mesh.triangles().first());
  meshElement.appendChild(verticesElement);

  for (int i = 0; i < mesh.triangles().size(); i++) {
    QDomElement trianglesElement = writeColladaLibraryGeometryMeshTriangles(document, mesh.triangles().at(i));
    meshElement.appendChild(trianglesElement);
  }

  return meshElement;
}

QDomElement QCollada::Collada::writeColladaLibraryGeometryMeshSource(QDomDocument &document, const Source &source,
  const QString &sourceId) {
  QDomElement sourceElement = document.createElement("source");
  sourceElement.setAttribute("id", sourceId);
  QDomElement techniqueElement = document.createElement("technique_common");

  QDomElement accessorElement = document.createElement("accessor");
  accessorElement.setAttribute("source", QString("#%1").arg(sourceId));
  accessorElement.setAttribute("count", source.accessor().count());
  accessorElement.setAttribute("stride", source.accessor().stride());
  for (int i = 0; i < source.accessor().params().count(); i++) {
    QDomElement paramElement = document.createElement("param");
    paramElement.setAttribute("name", source.accessor().params().at(i).name);
    switch (source.accessor().params().at(i).type) {
      case Accessor::Param::FLOAT:
      paramElement.setAttribute("type", "float");
        break;
      case Accessor::Param::FLOAT4X4:
        paramElement.setAttribute("type", "float4x4");
        break;
      case Accessor::Param::NAME:
        paramElement.setAttribute("type", "name");
        break;
    }
    accessorElement.appendChild(paramElement);
  }

  techniqueElement.appendChild(accessorElement);

  const FloatSource* floatSource;
  const NameSource* nameSource;
  if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
    QDomElement floatArrayElement = document.createElement("float_array");
    floatArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    floatArrayElement.setAttribute("count", floatSource->count());

    QStringList floatValues;
    for (float val : floatSource->data()) {
      floatValues.append(QString::number(val, 'g', 9));
    }

    QDomText floatArrayText = document.createTextNode(floatValues.join(" "));
    floatArrayElement.appendChild(floatArrayText);

    sourceElement.appendChild(floatArrayElement);
  } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
    QDomElement nameArrayElement = document.createElement("Name_array");
    nameArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    nameArrayElement.setAttribute("count", nameSource->count());
    QDomText nameArrayText = document.createTextNode(nameSource->data().join(" "));
    nameArrayElement.appendChild(nameArrayText);

    sourceElement.appendChild(nameArrayElement);
  }

  sourceElement.appendChild(techniqueElement);

  return sourceElement;
}

QDomElement QCollada::Collada::writeColladaLibraryGeometryMeshVertices(QDomDocument &document, const Vertices &vertices, const Triangles& triangles) {
  QDomElement verticesElement = document.createElement("vertices");
  verticesElement.setAttribute("id", triangles.inputs()[Triangles::Semantic::VERTEX].first.mid(1));

  for (auto entry : vertices.inputs().asKeyValueRange()) {
    QDomElement inputElement = document.createElement("input");
    switch (entry.first) {
      case Vertices::POSITION:
        inputElement.setAttribute("semantic", "POSITION");
        inputElement.setAttribute("source", entry.second);
        break;
    }
    verticesElement.appendChild(inputElement);
  }

  return verticesElement;
}

QDomElement QCollada::Collada::writeColladaLibraryGeometryMeshTriangles(QDomDocument &document,
  const Triangles &triangles) {
  QDomElement trianglesElement = document.createElement("triangles");
  trianglesElement.setAttribute("material", triangles.material());
  trianglesElement.setAttribute("count", triangles.count());

  for (auto entry : triangles.inputs().asKeyValueRange()) {
    QDomElement inputElement = document.createElement("input");
    switch (entry.first) {
      case Triangles::VERTEX:
        inputElement.setAttribute("semantic", "VERTEX");
        break;
      case Triangles::NORMAL:
        inputElement.setAttribute("semantic", "NORMAL");
        break;
      case Triangles::TEXCOORD:
        inputElement.setAttribute("semantic", "TEXCOORD");
        break;
      case Triangles::COLOR:
        inputElement.setAttribute("semantic", "COLOR");
        break;
    }
    inputElement.setAttribute("source", entry.second.first);
    inputElement.setAttribute("offset", entry.second.second);

    trianglesElement.appendChild(inputElement);
  }

  QDomElement pElement = document.createElement("p");
  QStringList pValues;
  for (int val : triangles.p()) {
    pValues.append(QString::number(val));
  }
  QDomText pText = document.createTextNode(pValues.join(" "));
  pElement.appendChild(pText);
  trianglesElement.appendChild(pElement);

  return trianglesElement;
}

void QCollada::Collada::writeColladaLibraryAnimations(const Collada &collada, QDomDocument &document) {
  QDomElement libraryAnimations = document.createElement("library_animations");
  document.documentElement().appendChild(libraryAnimations);

  for (int i = 0; i < collada.animations().size(); i++) {
    const Animation* animation = collada.animations().values().at(i);
    writeColladaLibraryAnimation(*animation, document, collada.animations().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryAnimation(const Animation &animation, QDomDocument &document,
  const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryAnimations = document.elementsByTagName("library_animations").at(0).toElement();

  QDomElement animationElement = document.createElement("animation");
  animationElement.setAttribute("id", id);
  animationElement.setAttribute("name", id);

  for (int i = 0; i < animation.sources().size(); i++) {
    QDomElement sourceElement = writeColladaLibraryAnimationSource(document, animation.getSource(QString("#%1").arg(animation.sources().at(i))), animation.sources().at(i));
    animationElement.appendChild(sourceElement);
  }

  QDomElement samplerElement = writeColladaLibraryAnimationSampler(document, animation.sampler(), animation.channel());
  animationElement.appendChild(samplerElement);

  QDomElement channelElement = document.createElement("channel");
  channelElement.setAttribute("source", animation.channel().source());
  channelElement.setAttribute("target", animation.channel().target());
  animationElement.appendChild(channelElement);

  libraryAnimations.appendChild(animationElement);
}

QDomElement QCollada::Collada::writeColladaLibraryAnimationSource(QDomDocument &document, const Source &source,
  const QString &sourceId) {
  QDomElement sourceElement = document.createElement("source");
  sourceElement.setAttribute("id", sourceId);
  QDomElement techniqueElement = document.createElement("technique_common");

  QDomElement accessorElement = document.createElement("accessor");
  accessorElement.setAttribute("source", QString("#%1").arg(sourceId));
  accessorElement.setAttribute("count", source.accessor().count());
  accessorElement.setAttribute("stride", source.accessor().stride());
  for (int i = 0; i < source.accessor().params().count(); i++) {
    QDomElement paramElement = document.createElement("param");
    paramElement.setAttribute("name", source.accessor().params().at(i).name);
    switch (source.accessor().params().at(i).type) {
      case Accessor::Param::FLOAT:
        paramElement.setAttribute("type", "float");
        break;
      case Accessor::Param::FLOAT4X4:
        paramElement.setAttribute("type", "float4x4");
        break;
      case Accessor::Param::NAME:
        paramElement.setAttribute("type", "name");
        break;
    }
    accessorElement.appendChild(paramElement);
  }

  techniqueElement.appendChild(accessorElement);

  const FloatSource* floatSource;
  const NameSource* nameSource;
  if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
    QDomElement floatArrayElement = document.createElement("float_array");
    floatArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    floatArrayElement.setAttribute("count", floatSource->count());

    QStringList floatValues;
    for (float val : floatSource->data()) {
      floatValues.append(QString::number(val, 'g', 9));
    }

    QDomText floatArrayText = document.createTextNode(floatValues.join(" "));
    floatArrayElement.appendChild(floatArrayText);

    sourceElement.appendChild(floatArrayElement);
  } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
    QDomElement nameArrayElement = document.createElement("Name_array");
    nameArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    nameArrayElement.setAttribute("count", nameSource->count());
    QDomText nameArrayText = document.createTextNode(nameSource->data().join(" "));
    nameArrayElement.appendChild(nameArrayText);

    sourceElement.appendChild(nameArrayElement);
  }

  sourceElement.appendChild(techniqueElement);

  return sourceElement;
}

QDomElement QCollada::Collada::writeColladaLibraryAnimationSampler(QDomDocument &document, const Sampler &sampler, const Channel& channel) {
  QDomElement samplerElement = document.createElement("sampler");
  samplerElement.setAttribute("id", channel.source().mid(1));

  for (auto entry : sampler.inputs().asKeyValueRange()) {
    QDomElement inputElement = document.createElement("input");
    switch (entry.first) {
      case Sampler::INPUT:
        inputElement.setAttribute("semantic", "INPUT");
        break;
      case Sampler::OUTPUT:
        inputElement.setAttribute("semantic", "OUTPUT");
        break;
      case Sampler::INTERPOLATION:
        inputElement.setAttribute("semantic", "INTERPOLATION");
        break;
    }
    inputElement.setAttribute("source", entry.second);
    samplerElement.appendChild(inputElement);
  }

  return samplerElement;
}

void QCollada::Collada::writeColladaLibraryAnimationClips(const Collada &collada, QDomDocument &document) {
  QDomElement libraryAnimationClips = document.createElement("library_animation_clips");
  document.documentElement().appendChild(libraryAnimationClips);

  for (int i = 0; i < collada.animationClips().size(); i++) {
    const AnimationClip* animationClip = collada.animationClips().values().at(i);
    writeColladaLibraryAnimationClip(*animationClip, document, collada.animationClips().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryAnimationClip(const AnimationClip &animationClip, QDomDocument &document,
  const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryAnimationClips = document.elementsByTagName("library_animation_clips").at(0).toElement();

  QDomElement animationClipElement = document.createElement("animation_clip");
  animationClipElement.setAttribute("id", id);
  animationClipElement.setAttribute("name", animationClip.name());

  for (int i = 0; i < animationClip.instanceAnimations().size(); i++) {
    QDomElement instanceAnimationElement = document.createElement("instance_animation");
    instanceAnimationElement.setAttribute("url", animationClip.instanceAnimations().at(i).url());

    animationClipElement.appendChild(instanceAnimationElement);
  }

  libraryAnimationClips.appendChild(animationClipElement);
}

void QCollada::Collada::writeColladaLibraryControllers(const Collada &collada, QDomDocument &document) {
  QDomElement libraryControllers = document.createElement("library_controllers");
  document.documentElement().appendChild(libraryControllers);

  for (int i = 0; i < collada.controllers().size(); i++) {
    const Controller* controller = collada.controllers().values().at(i);
    writeColladaLibraryController(*controller, document, collada.controllers().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryController(const Controller &controller, QDomDocument &document,
const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryControllers = document.elementsByTagName("library_controllers").at(0).toElement();

  QDomElement controllerElement = document.createElement("controller");
  controllerElement.setAttribute("id", id);

  QDomElement skinElement = writeColladaLibraryControllerSkin(document, controller.skin());
  controllerElement.appendChild(skinElement);

  libraryControllers.appendChild(controllerElement);
}

QDomElement QCollada::Collada::writeColladaLibraryControllerSkin(QDomDocument &document, const Skin &skin) {
  QDomElement skinElement = document.createElement("skin");
  skinElement.setAttribute("source", skin.source());

  QDomElement bindShapeMatrixElement = document.createElement("bind_shape_matrix");
  QStringList bindShapeMatrixValues;
  for (int i = 0; i < 16; i++) {
    QVector4D row = skin.bindShapeMatrix().row(i/4);
    bindShapeMatrixValues.append(QString::number(row[i % 4], 'g', 9));
  }
  QDomText bindShapeMatrixText = document.createTextNode(bindShapeMatrixValues.join(" "));
  bindShapeMatrixElement.appendChild(bindShapeMatrixText);
  skinElement.appendChild(bindShapeMatrixElement);

  for (int i = 0; i < skin.sources().size(); i++) {
    QDomElement sourceElement = writeColladaLibraryControllerSkinSource(document, skin.getSource(QString("#%1").arg(skin.sources().at(i))), skin.sources().at(i));
    skinElement.appendChild(sourceElement);
  }

  QDomElement jointsElement = writeColladaLibraryControllerSkinJoints(document, skin.joints());
  skinElement.appendChild(jointsElement);

  QDomElement vertexWeightsElement = writeColladaLibraryControllerSkinVertexWeights(document, skin.vertexWeights());
  skinElement.appendChild(vertexWeightsElement);

  return skinElement;
}

QDomElement QCollada::Collada::writeColladaLibraryControllerSkinSource(QDomDocument &document, const Source &source,
  const QString &sourceId) {
  QDomElement sourceElement = document.createElement("source");
  sourceElement.setAttribute("id", sourceId);
  QDomElement techniqueElement = document.createElement("technique_common");

  QDomElement accessorElement = document.createElement("accessor");
  accessorElement.setAttribute("source", QString("#%1").arg(sourceId));
  accessorElement.setAttribute("count", source.accessor().count());
  accessorElement.setAttribute("stride", source.accessor().stride());
  for (int i = 0; i < source.accessor().params().count(); i++) {
    QDomElement paramElement = document.createElement("param");
    paramElement.setAttribute("name", source.accessor().params().at(i).name);
    switch (source.accessor().params().at(i).type) {
      case Accessor::Param::FLOAT:
        paramElement.setAttribute("type", "float");
        break;
      case Accessor::Param::FLOAT4X4:
        paramElement.setAttribute("type", "float4x4");
        break;
      case Accessor::Param::NAME:
        paramElement.setAttribute("type", "name");
        break;
    }
    accessorElement.appendChild(paramElement);
  }

  techniqueElement.appendChild(accessorElement);

  const FloatSource* floatSource;
  const NameSource* nameSource;
  if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
    QDomElement floatArrayElement = document.createElement("float_array");
    floatArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    floatArrayElement.setAttribute("count", floatSource->count());

    QStringList floatValues;
    for (float val : floatSource->data()) {
      floatValues.append(QString::number(val, 'g', 9));
    }

    QDomText floatArrayText = document.createTextNode(floatValues.join(" "));
    floatArrayElement.appendChild(floatArrayText);

    sourceElement.appendChild(floatArrayElement);
  } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
    QDomElement nameArrayElement = document.createElement("Name_array");
    nameArrayElement.setAttribute("id", QString("%1-arr").arg(sourceId));
    nameArrayElement.setAttribute("count", nameSource->count());
    QDomText nameArrayText = document.createTextNode(nameSource->data().join(" "));
    nameArrayElement.appendChild(nameArrayText);

    sourceElement.appendChild(nameArrayElement);
  }

  sourceElement.appendChild(techniqueElement);

  return sourceElement;
}

QDomElement QCollada::Collada::
writeColladaLibraryControllerSkinJoints(QDomDocument &document, const Joints &joints) {
  QDomElement jointsElement = document.createElement("joints");

  for (auto entry : joints.inputs().asKeyValueRange()) {
    QDomElement inputElement = document.createElement("input");
    switch (entry.first) {
      case Joints::JOINT:
        inputElement.setAttribute("semantic", "JOINT");
        break;
      case Joints::INV_BIND_MATRIX:
        inputElement.setAttribute("semantic", "INV_BIND_MATRIX");
        break;
    }
    inputElement.setAttribute("source", entry.second);
    jointsElement.appendChild(inputElement);
  }

  return jointsElement;
}

QDomElement QCollada::Collada::writeColladaLibraryControllerSkinVertexWeights(QDomDocument &document,
  const VertexWeights &vertexWeights) {
  QDomElement vertexWeightsElement = document.createElement("vertex_weights");
  vertexWeightsElement.setAttribute("count", vertexWeights.count());

  for (auto entry : vertexWeights.inputs().asKeyValueRange()) {
    QDomElement inputElement = document.createElement("input");
    switch (entry.first) {
      case VertexWeights::JOINT:
        inputElement.setAttribute("semantic", "JOINT");
        break;
      case VertexWeights::WEIGHT:
        inputElement.setAttribute("semantic", "WEIGHT");
        break;
    }
    inputElement.setAttribute("source", entry.second.first);
    inputElement.setAttribute("offset", entry.second.second);

    vertexWeightsElement.appendChild(inputElement);
  }

  QDomElement vcountElement = document.createElement("vcount");
  QStringList vcountValues;
  for (int val : vertexWeights.vcount()) {
    vcountValues.append(QString::number(val));
  }
  QDomText vcountText = document.createTextNode(vcountValues.join(" "));
  vcountElement.appendChild(vcountText);
  vertexWeightsElement.appendChild(vcountElement);

  QDomElement vElement = document.createElement("v");
  QStringList vValues;
  for (int val : vertexWeights.v()) {
    vValues.append(QString::number(val));
  }
  QDomText vText = document.createTextNode(vValues.join(" "));
  vElement.appendChild(vText);
  vertexWeightsElement.appendChild(vElement);

  return vertexWeightsElement;

}

void QCollada::Collada::writeColladaLibraryVisualScenes(const Collada &collada, QDomDocument &document) {
  QDomElement libraryVisualScenes = document.createElement("library_visual_scenes");
  document.documentElement().appendChild(libraryVisualScenes);

  for (int i = 0; i < collada.visualScenes().size(); i++) {
    const VisualScene* visualScene = collada.visualScenes().values().at(i);
    writeColladaLibraryVisualScene(*visualScene, document, collada.visualScenes().keys().at(i));
  }
}

void QCollada::Collada::writeColladaLibraryVisualScene(const VisualScene &visualScene, QDomDocument &document,
const QString &id) {
  QDomElement root = document.documentElement();

  QDomElement libraryVisualScenes = document.elementsByTagName("library_visual_scenes").at(0).toElement();

  QDomElement visualSceneElement = document.createElement("visual_scene");
  visualSceneElement.setAttribute("id", id);

  for (int i = 0; i < visualScene.root()->children().size(); i++) {
    QDomElement nodeElement = writeColladaLibraryVisualSceneNode(document, *visualScene.root()->children().at(i));
    visualSceneElement.appendChild(nodeElement);
  }

  libraryVisualScenes.appendChild(visualSceneElement);
}

QDomElement QCollada::Collada::writeColladaLibraryVisualSceneNode(QDomDocument &document, const Node &node) {
  QDomElement nodeElement = document.createElement("node");
  nodeElement.setAttribute("id", node.id());
  nodeElement.setAttribute("name", node.id());
  nodeElement.setAttribute("sid", node.sid());
  switch (node.type()) {
    case Node::NODE:
      nodeElement.setAttribute("type", "NODE");
      break;
    case Node::JOINT:
      nodeElement.setAttribute("type", "JOINT");
      break;
  }

  QDomElement matrixElement = document.createElement("matrix");
  matrixElement.setAttribute("sid", "transform");
  QStringList transformValues;
  for (int i = 0; i < 16; i++) {
    QVector4D row = node.transform().row(i/4);
    transformValues.append(QString::number(row[i % 4], 'g', 9));
  }
  QDomText matrixText = document.createTextNode(transformValues.join(" "));
  matrixElement.appendChild(matrixText);
  nodeElement.appendChild(matrixElement);

  const InstanceCamera* instanceCamera;
  const InstanceLight* instanceLight;
  const InstanceGeometry* instanceGeometry;
  const InstanceController* instanceController;
  if ((instanceCamera = dynamic_cast<const InstanceCamera*>(node.item()))) {
    QDomElement instanceCameraElement = document.createElement("instance_camera");
    instanceCameraElement.setAttribute("url", instanceCamera->url());
    nodeElement.appendChild(instanceCameraElement);
  } else if ((instanceLight = dynamic_cast<const InstanceLight*>(node.item()))) {
    QDomElement instanceLightElement = document.createElement("instance_light");
    instanceLightElement.setAttribute("url", instanceLight->url());
    nodeElement.appendChild(instanceLightElement);
  } else if ((instanceGeometry = dynamic_cast<const InstanceGeometry*>(node.item()))) {
    QDomElement instanceGeometryElement = document.createElement("instance_geometry");
    instanceGeometryElement.setAttribute("url", instanceGeometry->url());

    if (!instanceGeometry->instanceMaterials().isEmpty()) {
      QDomElement bindMaterialElement = document.createElement("bind_material");
      QDomElement techniqueElement = document.createElement("technique_common");

      for (int i = 0; i < instanceGeometry->instanceMaterials().size(); i++) {
        QDomElement instanceMaterialElement = document.createElement("instance_material");
        instanceMaterialElement.setAttribute("symbol", instanceGeometry->instanceMaterials().at(i).symbol());
        instanceMaterialElement.setAttribute("target", instanceGeometry->instanceMaterials().at(i).target());
        techniqueElement.appendChild(instanceMaterialElement);
      }
      bindMaterialElement.appendChild(techniqueElement);
      instanceGeometryElement.appendChild(bindMaterialElement);
    }
    nodeElement.appendChild(instanceGeometryElement);
  } else if ((instanceController = dynamic_cast<const InstanceController*>(node.item()))) {
    QDomElement instanceControllerElement = document.createElement("instance_controller");
    instanceControllerElement.setAttribute("url", instanceController->url());

    QDomElement skeletonElement = document.createElement("skeleton");
    QDomText skeletonText = document.createTextNode(instanceController->skeleton());
    skeletonElement.appendChild(skeletonText);
    instanceControllerElement.appendChild(skeletonElement);

    if (!instanceController->instanceMaterials().isEmpty()) {
      QDomElement bindMaterialElement = document.createElement("bind_material");
      QDomElement techniqueElement = document.createElement("technique_common");

      for (int i = 0; i < instanceController->instanceMaterials().size(); i++) {
        QDomElement instanceMaterialElement = document.createElement("instance_material");
        instanceMaterialElement.setAttribute("symbol", instanceController->instanceMaterials().at(i).symbol());
        instanceMaterialElement.setAttribute("target", instanceController->instanceMaterials().at(i).target());
        techniqueElement.appendChild(instanceMaterialElement);
      }
      bindMaterialElement.appendChild(techniqueElement);
      instanceControllerElement.appendChild(bindMaterialElement);
    }
    nodeElement.appendChild(instanceControllerElement);
  }

  for (int i = 0; i < node.children().size(); i++) {
    QDomElement childNodeElement = writeColladaLibraryVisualSceneNode(document, *node.children().at(i));
    nodeElement.appendChild(childNodeElement);
  }

  return nodeElement;
}

void QCollada::Collada::writeColladaScene(const Collada &collada, QDomDocument &document) {
  QDomElement sceneElement = document.createElement("scene");

  QDomElement instanceVisualSceneElement = document.createElement("instance_visual_scene");
  instanceVisualSceneElement.setAttribute("url", collada.scene()->instanceVisualScene().url());
  sceneElement.appendChild(instanceVisualSceneElement);

  document.documentElement().appendChild(sceneElement);
}

