#ifndef QCOLLADA_JSON_H
#define QCOLLADA_JSON_H

#include <QJsonObject>
#include <QJsonArray>

#include "../collada/collada.h"

namespace QCollada {
    class JSON {
    public:
        static Collada parse(const QString& filename);
        static Collada parse(QJsonDocument& document);
        static QJsonDocument toJSON(const Collada& collada);

    private:
      static void parseCollada(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryCameras(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryLights(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryImages(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryEffects(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryMaterials(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryGeometries(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryAnimations(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryAnimationClips(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryControllers(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryVisualScenes(QJsonDocument& document, Collada& collada);
      static void parseColladaScene(QJsonDocument& document, Collada& collada);
      static void parseColladaLibraryCamera(QJsonObject& cameraObject, Collada& collada);
      static void parseColladaLibraryLight(QJsonObject& lightObject, Collada& collada);
      static void parseColladaLibraryImage(QJsonObject& imageObject, Collada& collada);
      static void parseColladaLibraryEffect(QJsonObject& effectObject, Collada& collada);
      static void parseColladaLibraryMaterial(QJsonObject& materialObject, Collada& collada);
      static void parseColladaLibraryGeometry(QJsonObject& geometryObject, Collada& collada);
      static Mesh parseColladaLibraryGeometryMesh(QJsonObject& meshObject);
      static Source* parseColladaLibraryGeometryMeshSource(QJsonObject& sourceObject);
      static Vertices parseColladaLibraryGeometryMeshVertices(QJsonObject& verticesObject);
      static Triangles parseColladaLibraryGeometryMeshTriangles(QJsonObject& trianglesObject);
      static void parseColladaLibraryAnimation(QJsonObject& animationObject, Collada& collada);
      static void parseColladaLibraryAnimationClip(QJsonObject& animationClipObject, Collada& collada);
      static Source* parseColladaLibraryAnimationSource(QJsonObject& sourceObject);
      static Sampler parseColladaLibraryAnimationSampler(QJsonObject& samplerObject);
      static Channel parseColladaLibrarayAnimationChannel(QJsonObject& channelObject);
      static void parseColladaLibraryController(QJsonObject& controllerObject, Collada& collada);
      static Skin parseColladaLibraryControllerSkin(QJsonObject& skinObject);
      static Source* parseColladaLibraryControllerSkinSource(QJsonObject& sourceObject);
      static Joints parseColladaLibraryControllerSkinJoints(QJsonObject& jointsObject);
      static VertexWeights parseColladaLibraryControllerSkinVertexWeights(QJsonObject& vertexWeightsObject);
      static void parseColladaLibraryVisualScene(QJsonObject& visualSceneObject, Collada& collada);
      static Node* parseColladaLibraryVisualSceneNode(QJsonObject& nodeObject);

      static void writeCollada(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryCameras(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryCamera(const Camera& camera, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryLights(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryLight(const Light& light, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryImages(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryImage(const Image& image, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryEffects(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryEffect(const Effect& effect, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryMaterials(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryMaterial(const Material& material, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryGeometries(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryGeometry(const Geometry& geometry, QJsonDocument& document, const QString& id);
      static QJsonObject writeColladaLibraryGeometryMesh(QJsonDocument& document, const Mesh& mesh, const QString& geometryId);
      static QJsonObject writeColladaLibraryGeometryMeshSource(QJsonDocument& document, const Source& source, const QString& sourceId);
      static QJsonObject writeColladaLibraryGeometryMeshVertices(QJsonDocument& document, const Vertices& vertices, const Triangles& triangles);
      static QJsonObject writeColladaLibraryGeometryMeshTriangles(QJsonDocument& document, const Triangles& triangles);
      static void writeColladaLibraryAnimations(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryAnimation(const Animation& animation, QJsonDocument& document, const QString& id);
      static QJsonObject writeColladaLibraryAnimationSource(QJsonDocument& document, const Source& source, const QString& sourceId);
      static QJsonObject writeColladaLibraryAnimationSampler(QJsonDocument& document, const Sampler& sampler, const Channel& channel);
      static void writeColladaLibraryAnimationClips(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryAnimationClip(const AnimationClip& animationClip, QJsonDocument& document, const QString& id);
      static void writeColladaLibraryControllers(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryController(const Controller& controller, QJsonDocument& document, const QString& id);
      static QJsonObject writeColladaLibraryControllerSkin(QJsonDocument& document, const Skin& skin);
      static QJsonObject writeColladaLibraryControllerSkinSource(QJsonDocument& document, const Source& source, const QString& sourceId);
      static QJsonObject writeColladaLibraryControllerSkinJoints(QJsonDocument& document, const Joints& joints);
      static QJsonObject writeColladaLibraryControllerSkinVertexWeights(QJsonDocument& document, const VertexWeights& vertexWeights);
      static void writeColladaLibraryVisualScenes(const Collada& collada, QJsonDocument& document);
      static void writeColladaLibraryVisualScene(const VisualScene& visualScene, QJsonDocument& document, const QString& id);
      static QJsonObject writeColladaLibraryVisualSceneNode(QJsonDocument& document, const Node& node);
      static void writeColladaScene(const Collada& collada, QJsonDocument& document);
    };
} // QCollada

#endif //QCOLLADA_JSON_H
