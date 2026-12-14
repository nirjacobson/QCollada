#ifndef QCOLLADA_COLLADA_H
#define QCOLLADA_COLLADA_H

#include "../QCollada_global.h"

#include <QMap>
#include <QString>
#include <QFile>
#include <QRegularExpression>

#include "../asset/asset.h"
#include "../asset/common/floatsource.h"
#include "../asset/common/namesource.h"
#include "../asset/effect/effect.h"
#include "../asset/image.h"
#include "../asset/camera.h"
#include "../asset/light.h"
#include "../asset/pointlight.h"
#include "../asset/controller/controller.h"
#include "../asset/material.h"
#include "../asset/geometry/geometry.h"
#include "../asset/animation/animation.h"
#include "../asset/animationclip.h"
#include "../asset/geometry/triangles.h"
#include "../asset/geometry/vertices.h"
#include "../asset/visualscene/visualscene.h"
#include "../asset/perspectivecamera.h"
#include "../asset/pointlight.h"
#include "../instance/instancecamera.h"
#include "../instance/instancelight.h"
#include "../instance/instancegeometry.h"
#include "../instance/instancecontroller.h"
#include "../asset/controller/controller.h"
#include "../asset/common/floatsource.h"
#include "../asset/common/namesource.h"
#include "scene.h"

namespace QCollada {
  class QCOLLADA_EXPORT Collada
  {
    friend class XML;
    friend class JSON;

    public:
      Collada();
      Collada(const Collada& other);
      ~Collada();

      void addCamera(const QString& id, Camera* camera);
      void addLight(const QString& id, Light* light);
      void addImage(const QString& id, Image* image);
      void addEffect(const QString& id, Effect* effect);
      void addMaterial(const QString& id, Material* material);
      void addGeometry(const QString& id, Geometry* geometry);
      void addAnimation(const QString& id, Animation* animation);
      void addAnimationClip(const QString& id, AnimationClip* animationClip);
      void addController(const QString& id, Controller* controller);
      void addVisualScene(const QString& id, VisualScene* visualScene);

      const QMap<QString, Camera*>& cameras() const;
      const QMap<QString, Light*>& lights() const;
      const QMap<QString, Image*>& images() const;
      const QMap<QString, Effect*>& effects() const;
      const QMap<QString, Material*>& materials() const;
      const QMap<QString, Geometry*>& geometries() const;
      const QMap<QString, Animation*>& animations() const;
      const QMap<QString, AnimationClip*>& animationClips() const;
      const QMap<QString, Controller*>& controllers() const;
      const QMap<QString, VisualScene*>& visualScenes() const;
      const Scene* scene() const;

      const Asset* resolve(const QString& url) const;

      Collada& operator=(Collada& other);
      Collada& operator=(const Collada& other) = delete;

    private:
      QMap<QString, Camera*> _cameras;
      QMap<QString, Light*> _lights;
      QMap<QString, Image*> _images;
      QMap<QString, Effect*> _effects;
      QMap<QString, Material*> _materials;
      QMap<QString, Geometry*> _geometries;
      QMap<QString, Animation*> _animations;
      QMap<QString, AnimationClip*> _animationClips;
      QMap<QString, Controller*> _controllers;
      QMap<QString, VisualScene*> _visualScenes;
      Scene* _scene;
  };
}

#endif // QCOLLADA_COLLADA_H
