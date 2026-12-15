#ifndef QCOLLADA_XML_H
#define QCOLLADA_XML_H

#include <QDomDocument>

#include "../asset/asset.h"
#include "../asset/effect/effect.h"
#include "../asset/image.h"
#include "../asset/camera.h"
#include "../asset/perspectivecamera.h"
#include "../asset/light.h"
#include "../asset/controller/controller.h"
#include "../asset/material.h"
#include "../asset/geometry/geometry.h"
#include "../asset/animation/animation.h"
#include "../asset/animationclip.h"
#include "../asset/geometry/triangles.h"
#include "../asset/geometry/vertices.h"
#include "../asset/visualscene/visualscene.h"
#include "../instance/instancecamera.h"
#include "../instance/instancelight.h"
#include "../instance/instancegeometry.h"
#include "../instance/instancecontroller.h"
#include "../asset/controller/controller.h"

#include "../collada/collada.h"
#include "../collada/scene.h"

namespace QCollada {
    class XML {
    public:
        static Collada parse(const QString& filename);
        static QDomDocument toXML(const Collada& collada);

    private:
      static void parseCollada(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryCameras(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryLights(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryImages(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryEffects(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryMaterials(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryGeometries(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryAnimations(QDomDocument& document, Collada& collada, QMap<QString, QStringList>& animationGroups);
      static void parseColladaLibraryAnimationClips(QDomDocument& document, Collada& collada, const QMap<QString, QStringList>& animationGroups);
      static void parseColladaLibraryControllers(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryVisualScenes(QDomDocument& document, Collada& collada);
      static void parseColladaScene(QDomDocument& document, Collada& collada);
      static void parseColladaLibraryCamera(QDomElement& cameraElement, Collada& collada);
      static void parseColladaLibraryLight(QDomElement& lightElement, Collada& collada);
      static void parseColladaLibraryImage(QDomElement& imageElement, Collada& collada);
      static void parseColladaLibraryEffect(QDomElement& effectElement, Collada& collada);
      static void parseColladaLibraryMaterial(QDomElement& materialElement, Collada& collada);
      static void parseColladaLibraryGeometry(QDomElement& geometryElement, Collada& collada);
      static Mesh parseColladaLibraryGeometryMesh(QDomElement& meshElement);
      static Source* parseColladaLibraryGeometryMeshSource(QDomElement& sourceElement);
      static Vertices parseColladaLibraryGeometryMeshVertices(QDomElement& verticesElement);
      static Triangles parseColladaLibraryGeometryMeshTriangles(QDomElement& trianglesElement);
      static QStringList parseColladaLibraryAnimation(QDomElement& animationElement, const QList<QDomElement>& ancestors, Collada& collada, QMap<QString, QStringList>& animationGroups);
      static void parseColladaLibraryAnimationClip(QDomElement& animationClipElement, Collada& collada, const QMap<QString, QStringList>& animationGroups);
      static Source* parseColladaLibraryAnimationSource(QDomElement& sourceElement);
      static Sampler parseColladaLibraryAnimationSampler(QDomElement& samplerElement);
      static Channel parseColladaLibrarayAnimationChannel(QDomElement& channelElement);
      static void parseColladaLibraryController(QDomElement& controllerElement, Collada& collada);
      static Skin parseColladaLibraryControllerSkin(QDomElement& skinElement);
      static Source* parseColladaLibraryControllerSkinSource(QDomElement& sourceElement);
      static Joints parseColladaLibraryControllerSkinJoints(QDomElement& jointsElement);
      static VertexWeights parseColladaLibraryControllerSkinVertexWeights(QDomElement& vertexWeightsElement);
      static void parseColladaLibraryVisualScene(QDomElement& visualSceneElement, Collada& collada);
      static Node* parseColladaLibraryVisualSceneNode(QDomElement& nodeElement);
      static QList<QDomElement> directDescendentsByTagName(QDomElement& parent, const QString& tagName);

      static void writeCollada(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryCameras(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryCamera(const Camera& camera, QDomDocument& document, const QString& id);
      static void writeColladaLibraryLights(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryLight(const Light& light, QDomDocument& document, const QString& id);
      static void writeColladaLibraryImages(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryImage(const Image& image, QDomDocument& document, const QString& id);
      static void writeColladaLibraryEffects(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryEffect(const Effect& effect, QDomDocument& document, const QString& id);
      static void writeColladaLibraryMaterials(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryMaterial(const Material& material, QDomDocument& document, const QString& id);
      static void writeColladaLibraryGeometries(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryGeometry(const Geometry& geometry, QDomDocument& document, const QString& id);
      static QDomElement writeColladaLibraryGeometryMesh(QDomDocument& document, const Mesh& mesh, const QString& geometryId);
      static QDomElement writeColladaLibraryGeometryMeshSource(QDomDocument& document, const Source& source, const QString& sourceId);
      static QDomElement writeColladaLibraryGeometryMeshVertices(QDomDocument& document, const Vertices& vertices, const Triangles& triangles);
      static QDomElement writeColladaLibraryGeometryMeshTriangles(QDomDocument& document, const Triangles& triangles);
      static void writeColladaLibraryAnimations(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryAnimation(const Animation& animation, QDomDocument& document, const QString& id);
      static QDomElement writeColladaLibraryAnimationSource(QDomDocument& document, const Source& source, const QString& sourceId);
      static QDomElement writeColladaLibraryAnimationSampler(QDomDocument& document, const Sampler& sampler, const Channel& channel);
      static void writeColladaLibraryAnimationClips(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryAnimationClip(const AnimationClip& animationClip, QDomDocument& document, const QString& id);
      static void writeColladaLibraryControllers(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryController(const Controller& controller, QDomDocument& document, const QString& id);
      static QDomElement writeColladaLibraryControllerSkin(QDomDocument& document, const Skin& skin);
      static QDomElement writeColladaLibraryControllerSkinSource(QDomDocument& document, const Source& source, const QString& sourceId);
      static QDomElement writeColladaLibraryControllerSkinJoints(QDomDocument& document, const Joints& joints);
      static QDomElement writeColladaLibraryControllerSkinVertexWeights(QDomDocument& document, const VertexWeights& vertexWeights);
      static void writeColladaLibraryVisualScenes(const Collada& collada, QDomDocument& document);
      static void writeColladaLibraryVisualScene(const VisualScene& visualScene, QDomDocument& document, const QString& id);
      static QDomElement writeColladaLibraryVisualSceneNode(QDomDocument& document, const Node& node);
      static void writeColladaScene(const Collada& collada, QDomDocument& document);
    };
} // QCollada

#endif //QCOLLADA_XML_H
