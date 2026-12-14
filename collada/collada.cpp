#include "collada.h"


QCollada::Collada::Collada()
  : _scene(nullptr)
{

}

QCollada::Collada::Collada(const QCollada::Collada& other)
  : _cameras(other._cameras)
  , _lights(other._lights)
  , _images(other._images)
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
  for (const Image* image : _images.values()) {
    delete image;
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

QCollada::Collada & QCollada::Collada::operator=(Collada &other) {
  _cameras = other._cameras;
  _lights = other._lights;
  _images = other._images;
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
  other._images.clear();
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
