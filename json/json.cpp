//
// Created by nir on 12/14/26.
//

#include "json.h"

QCollada::Collada QCollada::JSON::parse(const QString &filename) {
    QFile file(filename);

    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Check your file";
        return {};
    }

    QJsonDocument document = QJsonDocument::fromJson(file.readAll());

    return parse(document);
}

QCollada::Collada QCollada::JSON::parse(QJsonDocument &document) {
    Collada collada;
    parseCollada(document, collada);
    return collada;
}

QJsonDocument QCollada::JSON::toJSON(const Collada &collada) {
    QJsonDocument document;
    writeCollada(collada, document);

    return document;
}

void QCollada::JSON::parseCollada(QJsonDocument &document, Collada &collada) {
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

void QCollada::JSON::parseColladaLibraryCameras(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryCamerasArray = document.object()["library_cameras"].toArray();

    for (int i = 0; i < libraryCamerasArray.size(); i++) {
        QJsonObject cameraObject = libraryCamerasArray[i].toObject();
        parseColladaLibraryCamera(cameraObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryLights(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryLightsArray = document.object()["library_lights"].toArray();

    for (int i = 0; i < libraryLightsArray.size(); i++) {
        QJsonObject lightObject = libraryLightsArray[i].toObject();
        parseColladaLibraryLight(lightObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryImages(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryImagesArray = document.object()["library_images"].toArray();

    for (int i = 0; i < libraryImagesArray.size(); i++) {
        QJsonObject imageObject = libraryImagesArray[i].toObject();
        parseColladaLibraryImage(imageObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryEffects(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryEffectsArray = document.object()["library_effects"].toArray();

    for (int i = 0; i < libraryEffectsArray.size(); i++) {
        QJsonObject effectObject = libraryEffectsArray[i].toObject();
        parseColladaLibraryEffect(effectObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryMaterials(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryMaterialsArray = document.object()["library_materials"].toArray();

    for (int i = 0; i < libraryMaterialsArray.size(); i++) {
        QJsonObject materialObject = libraryMaterialsArray[i].toObject();
        parseColladaLibraryMaterial(materialObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryGeometries(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryGeometriesArray = document.object()["library_geometries"].toArray();

    for (int i = 0; i < libraryGeometriesArray.size(); i++) {
        QJsonObject geometryObject = libraryGeometriesArray[i].toObject();
        parseColladaLibraryGeometry(geometryObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryAnimations(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryAnimationsArray = document.object()["library_animations"].toArray();

    for (int i = 0; i < libraryAnimationsArray.size(); i++) {
        QJsonObject animationObject = libraryAnimationsArray[i].toObject();
        parseColladaLibraryAnimation(animationObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryAnimationClips(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryAnimationClipsArray = document.object()["library_animation_clips"].toArray();

    for (int i = 0; i < libraryAnimationClipsArray.size(); i++) {
        QJsonObject animationClipObject = libraryAnimationClipsArray[i].toObject();
        parseColladaLibraryAnimationClip(animationClipObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryControllers(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryControllersArray = document.object()["library_controllers"].toArray();

    for (int i = 0; i < libraryControllersArray.size(); i++) {
        QJsonObject controllerObject = libraryControllersArray[i].toObject();
        parseColladaLibraryController(controllerObject, collada);
    }
}

void QCollada::JSON::parseColladaLibraryVisualScenes(QJsonDocument &document, Collada &collada) {
    QJsonArray libraryVisualScenesArray = document.object()["library_visual_scenes"].toArray();

    for (int i = 0; i < libraryVisualScenesArray.size(); i++) {
        QJsonObject visualSceneObject = libraryVisualScenesArray[i].toObject();
        parseColladaLibraryVisualScene(visualSceneObject, collada);
    }
}

void QCollada::JSON::parseColladaScene(QJsonDocument &document, Collada &collada) {
    if (!document.object().contains("scene")) {
        return;
    }

    QJsonObject sceneObject = document.object()["scene"].toObject();
    QJsonObject instanceVisualSceneObject = sceneObject["instance_visual_scene"].toObject();
    InstanceVisualScene instanceVisualScene(instanceVisualSceneObject["url"].toString());
    collada._scene = new Scene(instanceVisualScene);
}

void QCollada::JSON::parseColladaLibraryCamera(QJsonObject &cameraObject, Collada &collada) {
    QString id = cameraObject["id"].toString();

    if (cameraObject.contains("perspective")) {
        float xfov = cameraObject["perspective"].toObject()["xfov"].toDouble();
        float aspect = cameraObject["perspective"].toObject()["aspect_ratio"].toDouble();
        float znear = cameraObject["perspective"].toObject()["znear"].toDouble();
        float zfar = cameraObject["perspective"].toObject()["zfar"].toDouble();

        PerspectiveCamera* camera = new PerspectiveCamera(xfov, aspect, znear, zfar);
        collada.addCamera(id, camera);
    }
}

void QCollada::JSON::parseColladaLibraryLight(QJsonObject &lightObject, Collada &collada) {
    QString id = lightObject["id"].toString();

    if (lightObject.contains("point")) {
        QJsonObject pointObject = lightObject["point"].toObject();

        QJsonArray colorArray = pointObject["color"].toArray();
        QVector3D color;
        color.setX(colorArray[0].toDouble());
        color.setY(colorArray[1].toDouble());
        color.setZ(colorArray[2].toDouble());

        float constantAttenuation = pointObject["constant_attenuation"].toDouble();
        float linearAttenuation = pointObject["linear_attenuation"].toDouble();
        float quadraticAttenuation = pointObject["quadratic_attenuation"].toDouble();

        Light* light = new PointLight(color, constantAttenuation, linearAttenuation, quadraticAttenuation);

        collada.addLight(id, light);
    }
}

void QCollada::JSON::parseColladaLibraryImage(QJsonObject &imageObject, Collada &collada) {
    QString id = imageObject["id"].toString();

    Image* image = new Image(imageObject["init_from"].toString().trimmed());

    collada.addImage(id, image);
}

void QCollada::JSON::parseColladaLibraryEffect(QJsonObject &effectObject, Collada &collada) {
    QString id = effectObject["id"].toString();

    QJsonObject profileObject = effectObject["profile_COMMON"].toObject();
    QJsonObject phongObject = profileObject["technique"].toObject()["phong"].toObject();

    QJsonArray emissionColorArray = phongObject["emission"].toObject()["color"].toArray();
    QJsonArray ambientColorArray = phongObject["ambient"].toObject()["color"].toArray();

    QColor emissionColor(
        static_cast<float>(emissionColorArray[0].toDouble()) * 255,
        static_cast<float>(emissionColorArray[1].toDouble()) * 255,
        static_cast<float>(emissionColorArray[2].toDouble()) * 255,
        static_cast<float>(emissionColorArray[3].toDouble()) * 255);
    QColor ambientColor(
        static_cast<float>(ambientColorArray[0].toDouble()) * 255,
        static_cast<float>(ambientColorArray[1].toDouble()) * 255,
        static_cast<float>(ambientColorArray[2].toDouble()) * 255,
        static_cast<float>(ambientColorArray[3].toDouble()) * 255);

    QColor specularColor;
    if (phongObject.contains("specular")) {
        QJsonArray specularColorArray = phongObject["specular"].toObject()["color"].toArray();
        specularColor = QColor(
            static_cast<float>(specularColorArray[0].toDouble()) * 255,
            static_cast<float>(specularColorArray[1].toDouble()) * 255,
            static_cast<float>(specularColorArray[2].toDouble()) * 255,
            static_cast<float>(specularColorArray[3].toDouble()) * 255);
    }

    float shininess = 0.0f;
    if (phongObject.contains("shininess")) {
        shininess = phongObject["shininess"].toObject()["float"].toObject()["value"].toDouble();
    }

    QJsonObject diffuseObject = phongObject["diffuse"].toObject();
    QColor diffuseColor;

    Effect* effect;
    if (!diffuseObject.contains("texture")) {
        QJsonArray diffuseColorArray = diffuseObject["color"].toArray();
        diffuseColor = QColor(
            static_cast<float>(diffuseColorArray[0].toDouble()) * 255,
            static_cast<float>(diffuseColorArray[1].toDouble()) * 255,
            static_cast<float>(diffuseColorArray[2].toDouble()) * 255,
            static_cast<float>(diffuseColorArray[3].toDouble()) * 255);

        Phong phong(emissionColor, ambientColor, diffuseColor, specularColor, shininess);
        effect = new Effect(phong);
    } else {
        QJsonArray newparamArray = profileObject["newparams"].toArray();
        QString samplerSid = diffuseObject["texture"].toObject()["texture"].toString();

        QString surfaceSid;
        for (int i = 0; i < newparamArray.size(); i++) {
            QJsonObject newparamObject = newparamArray[i].toObject();
            if (newparamObject["sid"].toString() == samplerSid) {
                surfaceSid = newparamObject["sampler2D"].toObject()["source"].toString().trimmed();
                break;
            }
        }

        QString imageId;
        for (int i = 0; i < newparamArray.size(); i++) {
            QJsonObject newparamObject = newparamArray[i].toObject();
            if (newparamObject["sid"].toString() == surfaceSid) {
                imageId = newparamObject["surface"].toObject()["init_from"].toString().trimmed();
                break;
            }
        }

        Sampler2D sampler2D(imageId);

        Phong phong(emissionColor, ambientColor, diffuseColor, specularColor, shininess);
        effect = new Effect(phong, sampler2D);
    }

    collada.addEffect(id, effect);
}

void QCollada::JSON::parseColladaLibraryMaterial(QJsonObject &materialObject, Collada &collada) {
    QString id = materialObject["id"].toString();
    QString name = materialObject["name"].toString();

    QJsonObject instanceEffectObject = materialObject["instance_effect"].toObject();
    InstanceEffect instanceEffect(instanceEffectObject["url"].toString());

    Material* material = new Material(name, instanceEffect);

    collada.addMaterial(id, material);
}

void QCollada::JSON::parseColladaLibraryGeometry(QJsonObject &geometryObject, Collada &collada) {
    QString id = geometryObject["id"].toString();
    QJsonObject meshObject = geometryObject["mesh"].toObject();
    Mesh mesh = parseColladaLibraryGeometryMesh(meshObject);
    Geometry* geometry = new Geometry(mesh);

    collada.addGeometry(id, geometry);
}

QCollada::Mesh QCollada::JSON::parseColladaLibraryGeometryMesh(QJsonObject &meshObject) {
    QJsonArray sourceArray = meshObject["sources"].toArray();

    QMap<QString, Source*> sources;
    for (int i = 0; i < sourceArray.size(); i++) {
        QJsonObject sourceObject = sourceArray[i].toObject();
        Source* source = parseColladaLibraryGeometryMeshSource(sourceObject);
        sources.insert(sourceObject["id"].toString(), source);
    }

    QJsonObject verticesObject = meshObject["vertices"].toObject();
    Vertices vertices = parseColladaLibraryGeometryMeshVertices(verticesObject);

    QList<Triangles> triangles;
    QJsonArray trianglesArray = meshObject["triangles"].toArray();
    for (int i = 0; i < trianglesArray.size(); i++) {
        QJsonObject trianglesObject = trianglesArray[i].toObject();
        triangles.append( parseColladaLibraryGeometryMeshTriangles(trianglesObject) );
    }

    return Mesh(sources, vertices, triangles);
}

QCollada::Source* QCollada::JSON::parseColladaLibraryGeometryMeshSource(QJsonObject &sourceObject) {
    QJsonObject floatArrayObject = sourceObject["float_array"].toObject();
    int floatCount = floatArrayObject["count"].toInt();
    QList<float> data;
    QJsonArray dataComponents = floatArrayObject["value"].toArray();
    for (int i = 0; i < floatCount; i++) {
        data.append(dataComponents[i].toDouble());
    }

    Accessor accessor;

    QJsonObject accessorObject = sourceObject["technique_common"].toObject()["accessor"].toObject();
    QJsonArray accessorParamArray = accessorObject["params"].toArray();

    for (int i = 0; i < accessorParamArray.size(); i++) {
        QJsonObject paramObject = accessorParamArray[i].toObject();
        Accessor::Param param;
        param.name = paramObject["name"].toString();
        if (paramObject["type"].toString() == "float") {
            param.type = Accessor::Param::Type::FLOAT;
        }
        accessor.addParam(param);
    }

    accessor.setCount(accessorObject["count"].toInt());
    accessor.setStride(accessorObject["stride"].toInt());

    return new FloatSource(data, floatCount, accessor);
}

QCollada::Vertices QCollada::JSON::parseColladaLibraryGeometryMeshVertices(QJsonObject &verticesObject) {
    Vertices vertices;

    QJsonArray inputArray = verticesObject["inputs"].toArray();

    for (int i = 0; i < inputArray.size(); i++) {
        QJsonObject inputObject = inputArray[i].toObject();

        Vertices::Semantic semantic = Vertices::Semantic::POSITION;
        if (inputObject["semantic"].toString() == "POSITION") {
            semantic = Vertices::Semantic::POSITION;
        }
        vertices.addInput(semantic, inputObject["source"].toString());
    }

    return vertices;
}

QCollada::Triangles QCollada::JSON::parseColladaLibraryGeometryMeshTriangles(QJsonObject &trianglesObject) {
    QJsonArray inputArray = trianglesObject["inputs"].toArray();

    QMap<QCollada::Triangles::Semantic, QPair<QString, int>> inputs;
    for (int i = 0; i < inputArray.size(); i++) {
        QJsonObject inputObject = inputArray[i].toObject();

        Triangles::Semantic semantic = Triangles::Semantic::VERTEX;
        if (inputObject["semantic"].toString() == "VERTEX") {
            semantic = Triangles::Semantic::VERTEX;
        } else if (inputObject["semantic"].toString() == "NORMAL") {
            semantic = Triangles::Semantic::NORMAL;
        } else if (inputObject["semantic"].toString() == "TEXCOORD") {
            semantic = Triangles::Semantic::TEXCOORD;
        } else if (inputObject["semantic"].toString() == "COLOR") {
            semantic = Triangles::Semantic::COLOR;
        }

        inputs.insert(semantic, QPair<QString, int>(inputObject["source"].toString(), inputObject["offset"].toInt()));
    }

    QJsonArray pArray = trianglesObject["p"].toArray();
    QList<int> data;
    for (int i = 0; i < pArray.size(); i++) {
        data.append(pArray[i].toInt());
    }

    return Triangles(trianglesObject["count"].toInt(), trianglesObject["material"].toString(), inputs, data);
}

void QCollada::JSON::parseColladaLibraryAnimation(QJsonObject &animationObject, Collada &collada) {
    QString id = animationObject["id"].toString();
    QJsonArray sourceArray = animationObject["sources"].toArray();

    QMap<QString, Source*> sources;
    for (int i = 0; i < sourceArray.size(); i++) {
        QJsonObject sourceObject = sourceArray[i].toObject();
        Source* source = parseColladaLibraryAnimationSource(sourceObject);
        sources.insert(sourceObject["id"].toString(), source);
    }

    QJsonObject samplerObject = animationObject["sampler"].toObject();
    Sampler sampler = parseColladaLibraryAnimationSampler(samplerObject);

    QJsonObject channelObject = animationObject["channel"].toObject();
    Channel channel = parseColladaLibrarayAnimationChannel(channelObject);

    Animation* animation = new Animation(sources, sampler, channel);
    collada.addAnimation(id, animation);
}

void QCollada::JSON::parseColladaLibraryAnimationClip(QJsonObject &animationClipObject, Collada &collada) {
    QString id = animationClipObject["id"].toString();
    QString name = animationClipObject["name"].toString();
    QJsonArray instanceAnimationArray = animationClipObject["instance_animations"].toArray();

    QList<InstanceAnimation> instanceAnimations;
    for (int i = 0; i < instanceAnimationArray.size(); i++) {
        QJsonObject instanceAnimationObject = instanceAnimationArray[i].toObject();

        instanceAnimations.append(InstanceAnimation(instanceAnimationObject["url"].toString()));
    }

    AnimationClip* animationClip = new AnimationClip(name, instanceAnimations);
    collada.addAnimationClip(id, animationClip);
}

QCollada::Source* QCollada::JSON::parseColladaLibraryAnimationSource(QJsonObject &sourceObject) {
    Accessor accessor;

    QJsonObject accessorObject = sourceObject["technique_common"].toObject()["accessor"].toObject();
    QJsonArray accessorParamArray = accessorObject["params"].toArray();

    for (int i = 0; i < accessorParamArray.size(); i++) {
        QJsonObject paramObject = accessorParamArray[i].toObject();
        Accessor::Param param;
        param.name = paramObject["name"].toString();
        if (paramObject["type"].toString() == "float") {
            param.type = Accessor::Param::Type::FLOAT;
        } else if (paramObject["type"].toString() == "float4x4") {
            param.type = Accessor::Param::Type::FLOAT4X4;
        } else if (paramObject["type"].toString() == "name") {
            param.type = Accessor::Param::Type::NAME;
        }
        accessor.addParam(param);
    }

    accessor.setCount(accessorObject["count"].toInt());
    accessor.setStride(accessorObject["stride"].toInt());

    if (sourceObject.contains("float_array")) {
        QJsonObject floatArrayObject = sourceObject["float_array"].toObject();
        int count = floatArrayObject["count"].toInt();
        QList<float> data;
        QJsonArray dataComponents = floatArrayObject["value"].toArray();
        for (int i = 0; i < count; i++) {
            data.append(dataComponents[i].toDouble());
        }

        return new FloatSource(data, count, accessor);
    } else {
        QJsonObject nameArrayObject = sourceObject["Name_array"].toObject();
        int count = nameArrayObject["count"].toInt();
        QStringList dataComponents;
        QJsonArray nameArray = nameArrayObject["value"].toArray();
        for (int i = 0; i < nameArray.size(); i++) {
            dataComponents.append(nameArray[i].toString());
        }

        return new NameSource(dataComponents, count, accessor);
    }
}

QCollada::Sampler QCollada::JSON::parseColladaLibraryAnimationSampler(QJsonObject &samplerObject) {
    QJsonArray inputArray = samplerObject["inputs"].toArray();

    QMap<Sampler::Semantic, QString> inputs;
    for (int i = 0; i < inputArray.size(); i++) {
        QJsonObject inputObject = inputArray[i].toObject();
        Sampler::Semantic semantic = Sampler::Semantic::INPUT;
        if (inputObject["semantic"].toString() == "INPUT") {
            semantic = Sampler::Semantic::INPUT;
        } else if (inputObject["semantic"].toString() == "OUTPUT") {
            semantic = Sampler::Semantic::OUTPUT;
        } else if (inputObject["semantic"].toString() == "INTERPOLATION") {
            semantic = Sampler::Semantic::INTERPOLATION;
        }

        inputs.insert(semantic, inputObject["source"].toString());
    }

    return Sampler(inputs);
}

QCollada::Channel QCollada::JSON::parseColladaLibrarayAnimationChannel(QJsonObject &channelObject) {
    return Channel(channelObject["source"].toString(), channelObject["target"].toString());
}

void QCollada::JSON::parseColladaLibraryController(QJsonObject &controllerObject, Collada &collada) {
    QString id = controllerObject["id"].toString();

    QJsonObject skinObject = controllerObject["skin"].toObject();
    Skin skin = parseColladaLibraryControllerSkin(skinObject);

    Controller* controller = new Controller(skin);

    collada.addController(id, controller);
}

QCollada::Skin QCollada::JSON::parseColladaLibraryControllerSkin(QJsonObject &skinObject) {
    QJsonArray bindShapeMatrixArray = skinObject["bind_shape_matrix"].toArray();
    QMatrix4x4 bindShapeMatrix;
    for (int i = 0; i < 16; i++) {
        QVector4D row = bindShapeMatrix.row(i/4);
        switch (i % 4) {
            case 0:
                row.setX(bindShapeMatrixArray[i].toDouble());
                break;
            case 1:
                row.setY(bindShapeMatrixArray[i].toDouble());
                break;
            case 2:
                row.setZ(bindShapeMatrixArray[i].toDouble());
                break;
            case 3:
                row.setW(bindShapeMatrixArray[i].toDouble());
                break;
        }
        bindShapeMatrix.setRow(i/4, row);
    }

    QJsonArray sourceArray = skinObject["sources"].toArray();

    QMap<QString, Source*> sources;
    for (int i = 0; i < sourceArray.size(); i++) {
        QJsonObject sourceObject = sourceArray[i].toObject();
        Source* source = parseColladaLibraryControllerSkinSource(sourceObject);
        sources.insert(sourceObject["id"].toString(), source);
    }

    QJsonObject jointsObject = skinObject["joints"].toObject();
    Joints joints = parseColladaLibraryControllerSkinJoints(jointsObject);

    QJsonObject vertexWeightsObject = skinObject["vertex_weights"].toObject();
    VertexWeights vertexWeights = parseColladaLibraryControllerSkinVertexWeights(vertexWeightsObject);

    return Skin(skinObject["source"].toString(), bindShapeMatrix, sources, joints, vertexWeights);
}

QCollada::Source* QCollada::JSON::parseColladaLibraryControllerSkinSource(QJsonObject &sourceObject) {
    Accessor accessor;

    QJsonObject accessorObject = sourceObject["technique_common"].toObject()["accessor"].toObject();
    QJsonArray accessorParamArray = accessorObject["params"].toArray();

    for (int i = 0; i < accessorParamArray.size(); i++) {
        QJsonObject paramObject = accessorParamArray[i].toObject();
        Accessor::Param param;
        param.name = paramObject["name"].toString();
        if (paramObject["type"].toString() == "float") {
            param.type = Accessor::Param::Type::FLOAT;
        } else if (paramObject["type"].toString() == "float4x4") {
            param.type = Accessor::Param::Type::FLOAT4X4;
        } else if (paramObject["type"].toString() == "name") {
            param.type = Accessor::Param::Type::NAME;
        }
        accessor.addParam(param);
    }

    accessor.setCount(accessorObject["count"].toInt());
    accessor.setStride(accessorObject["stride"].toInt());

    if (sourceObject.contains("float_array")) {
        QJsonObject floatArrayObject = sourceObject["float_array"].toObject();
        int count = floatArrayObject["count"].toInt();
        QList<float> data;
        QJsonArray dataComponents = floatArrayObject["value"].toArray();
        for (int i = 0; i < count; i++) {
            data.append(dataComponents[i].toDouble());
        }

        return new FloatSource(data, count, accessor);
    } else {
        QJsonObject nameArrayObject = sourceObject["Name_array"].toObject();
        int count = nameArrayObject["count"].toInt();
        QStringList dataComponents;
        QJsonArray nameArray = nameArrayObject["value"].toArray();
        for (int i = 0; i < nameArray.size(); i++) {
            dataComponents.append(nameArray[i].toString());
        }

        return new NameSource(dataComponents, count, accessor);
    }
}

QCollada::Joints QCollada::JSON::parseColladaLibraryControllerSkinJoints(QJsonObject &jointsObject) {
    Joints joints;

    QJsonArray inputArray = jointsObject["inputs"].toArray();

    for (int i = 0; i < inputArray.size(); i++) {
        QJsonObject inputObject = inputArray[i].toObject();

        Joints::Semantic semantic = Joints::Semantic::JOINT;
        if (inputObject["semantic"].toString() == "JOINT") {
            semantic = Joints::Semantic::JOINT;
        } else if (inputObject["semantic"].toString() == "INV_BIND_MATRIX") {
            semantic = Joints::Semantic::INV_BIND_MATRIX;
        }

        joints.addInput(semantic, inputObject["source"].toString());
    }

    return joints;
}

QCollada::VertexWeights QCollada::JSON::parseColladaLibraryControllerSkinVertexWeights(QJsonObject &vertexWeightsObject) {
    QJsonArray inputArray = vertexWeightsObject["inputs"].toArray();

    QMap<QCollada::VertexWeights::Semantic, QPair<QString, int>> inputs;
    for (int i = 0; i < inputArray.size(); i++) {
        QJsonObject inputObject = inputArray[i].toObject();

        QCollada::VertexWeights::Semantic semantic = QCollada::VertexWeights::Semantic::JOINT;
        if (inputObject["semantic"].toString() == "JOINT") {
            semantic = QCollada::VertexWeights::Semantic::JOINT;
        } else if (inputObject["semantic"].toString() == "WEIGHT") {
            semantic = QCollada::VertexWeights::Semantic::WEIGHT;
        }

        inputs.insert(semantic, QPair<QString, int>(inputObject["source"].toString(), inputObject["offset"].toInt()));
    }

    QJsonArray vcountArray = vertexWeightsObject["vcount"].toArray();
    QList<int> vcountData;
    for (int i = 0; i < vcountArray.size(); i++) {
        vcountData.append(vcountArray[i].toInt());
    }

    QJsonArray vArray = vertexWeightsObject["v"].toArray();
    QList<int> vData;
    for (int i = 0; i < vArray.size(); i++) {
        vData.append(vArray[i].toInt());
    }

    return VertexWeights(vertexWeightsObject["count"].toInt(), vcountData, vData, inputs);
}

void QCollada::JSON::parseColladaLibraryVisualScene(QJsonObject &visualSceneObject, Collada &collada) {
    QString id = visualSceneObject["id"].toString();

    VisualScene* visualScene = new VisualScene;

    QJsonArray childNodeArray = visualSceneObject["children"].toArray();
    for (int i = 0; i < childNodeArray.size(); i++) {
        QJsonObject childObject = childNodeArray[i].toObject();
        Node* node = parseColladaLibraryVisualSceneNode(childObject);
        visualScene->root()->addChild(node);
    }

    collada.addVisualScene(id, visualScene);
}

QCollada::Node* QCollada::JSON::parseColladaLibraryVisualSceneNode(QJsonObject &nodeObject) {
    QMatrix4x4 matrix;
    if (nodeObject.contains("matrix")) {
        QJsonArray matrixArray = nodeObject["matrix"].toObject()["value"].toArray();

        for (int i = 0; i < 16; i += 4) {
            QVector4D row;
            row.setX(matrixArray[i+0].toDouble());
            row.setY(matrixArray[i+1].toDouble());
            row.setZ(matrixArray[i+2].toDouble());
            row.setW(matrixArray[i+3].toDouble());
            matrix.setRow(i / 4, row);
        }
    }

    NodeItem* nodeItem = nullptr;
    QJsonObject instanceObject;
    if (nodeObject.contains("instance_camera")) {
        instanceObject = nodeObject["instance_camera"].toObject();
        nodeItem = new InstanceCamera(instanceObject["url"].toString());
    }
    if (nodeObject.contains("instance_light")) {
        instanceObject = nodeObject["instance_light"].toObject();
        nodeItem = new InstanceLight(instanceObject["url"].toString());
    }
    if (nodeObject.contains("instance_geometry")) {
        instanceObject = nodeObject["instance_geometry"].toObject();

        QList<InstanceMaterial> instanceMaterials;
        QJsonArray instanceMaterialArray = instanceObject["bind_material"].toObject()["technique_common"].toObject()["instance_materials"].toArray();
        for (int i = 0; i < instanceMaterialArray.size(); i++) {
            QJsonObject instanceMaterialObject = instanceMaterialArray[i].toObject();
            InstanceMaterial instanceMaterial(instanceMaterialObject["symbol"].toString(), instanceMaterialObject["target"].toString());
            instanceMaterials.append(instanceMaterial);
        }
        nodeItem = new InstanceGeometry(instanceObject["url"].toString(), instanceMaterials);
    }
    if (nodeObject.contains("instance_controller")) {
        instanceObject = nodeObject["instance_controller"].toObject();

        QList<InstanceMaterial> instanceMaterials;
        QJsonArray instanceMaterialArray = instanceObject["bind_material"].toObject()["technique_common"].toObject()["instance_materials"].toArray();
        for (int i = 0; i < instanceMaterialArray.size(); i++) {
            QJsonObject instanceMaterialObject = instanceMaterialArray[i].toObject();
            InstanceMaterial instanceMaterial(instanceMaterialObject["symbol"].toString(), instanceMaterialObject["target"].toString());
            instanceMaterials.append(instanceMaterial);
        }
        nodeItem = new InstanceController(instanceObject["url"].toString(), instanceObject["skeleton"].toString().trimmed(), instanceMaterials);
    }

    Node::Type type = Node::Type::NODE;
    if (nodeObject["type"].toString() == "NODE") {
        type = Node::Type::NODE;
    } else if (nodeObject["type"].toString() == "JOINT") {
        type = Node::Type::JOINT;
    }
    Node* node = new Node(nodeObject["id"].toString(), nodeObject["sid"].toString(), type, nodeItem, matrix);

    QJsonArray childNodeArray = nodeObject["children"].toArray();
    for (int i = 0; i < childNodeArray.size(); i++) {
        QJsonObject childNodeObject = childNodeArray[i].toObject();
        node->addChild(parseColladaLibraryVisualSceneNode(childNodeObject));
    }

    return node;
}

void QCollada::JSON::writeCollada(const Collada& collada, QJsonDocument& document) {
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

void QCollada::JSON::writeColladaLibraryCameras(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_cameras"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.cameras().size(); i++) {
        const Camera* camera = collada.cameras().values().at(i);
        writeColladaLibraryCamera(*camera, document, collada.cameras().keys().at(i));
    }


}

void QCollada::JSON::writeColladaLibraryCamera(const Camera &camera, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryCameras = root["library_cameras"].toArray();

    QJsonObject cameraObject;
    cameraObject["id"] = id;

    const PerspectiveCamera& perspectiveCamera = dynamic_cast<const PerspectiveCamera&>(camera);

    QJsonObject perspectiveObject;
    perspectiveObject["xfov"] = perspectiveCamera.xfov();
    perspectiveObject["aspect_ratio"] = perspectiveCamera.aspect();
    perspectiveObject["znear"] = perspectiveCamera.znear();
    perspectiveObject["zfar"] = perspectiveCamera.zfar();

    cameraObject["perspective"] = perspectiveObject;

    libraryCameras.append(cameraObject);
    root["library_cameras"] = libraryCameras;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryLights(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_lights"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.lights().size(); i++) {
        const Light* light = collada.lights().values().at(i);
        writeColladaLibraryLight(*light, document, collada.lights().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryLight(const Light &light, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryLights = root["library_lights"].toArray();

    QJsonObject lightObject;
    lightObject["id"] = id;

    const PointLight& pointLight = dynamic_cast<const PointLight&>(light);

    QJsonObject pointObject;
    pointObject["color"] = QJsonArray{
        pointLight.color().x(),
        pointLight.color().y(),
        pointLight.color().z()
    };
    pointObject["constant_attenuation"] = pointLight.constantAttenuation();
    pointObject["linear_attenuation"] = pointLight.linearAttenuation();
    pointObject["quadratic_attenuation"] = pointLight.quadraticAttenuation();

    lightObject["point"] = pointObject;

    libraryLights.append(lightObject);
    root["library_lights"] = libraryLights;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryImages(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_images"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.images().size(); i++) {
        const Image* image = collada.images().values().at(i);
        writeColladaLibraryImage(*image, document, collada.images().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryImage(const Image &image, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryImages = root["library_images"].toArray();

    QJsonObject imageObject;
    imageObject["id"] = id;
    imageObject["init_from"] = image.initFrom();

    libraryImages.append(imageObject);
    root["library_images"] = libraryImages;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryEffects(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_effects"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.effects().size(); i++) {
        const Effect* effect = collada.effects().values().at(i);
        writeColladaLibraryEffect(*effect, document, collada.effects().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryEffect(const Effect &effect, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryEffects = root["library_effects"].toArray();

    QJsonObject effectObject;
    effectObject["id"] = id;

    QJsonObject profileObject;

    QJsonObject techniqueObject;
    techniqueObject["sid"] = "common";

    QJsonObject phongObject;

    QJsonObject emissionObject;
    emissionObject["color"] = QJsonArray{
        effect.phong().emission().redF(),
        effect.phong().emission().greenF(),
        effect.phong().emission().blueF(),
        effect.phong().emission().alphaF()
    };

    QJsonObject ambientObject;
    ambientObject["color"] = QJsonArray{
        effect.phong().ambient().redF(),
        effect.phong().ambient().greenF(),
        effect.phong().ambient().blueF(),
        effect.phong().ambient().alphaF()
    };

    QJsonObject specularObject;
    specularObject["color"] = QJsonArray{
        effect.phong().specular().redF(),
        effect.phong().specular().greenF(),
        effect.phong().specular().blueF(),
        effect.phong().specular().alphaF()
    };

    QJsonObject diffuseObject;

    if (effect.sampler2D().has_value()) {
        QJsonObject newparamObject2;
        newparamObject2["sid"] = QString("%1-sampler").arg(effect.sampler2D().value().source());
        QJsonObject sampler2DObject;
        sampler2DObject["source"] = QString("%1-surface").arg(effect.sampler2D().value().source());
        newparamObject2["sampler2D"] = sampler2DObject;

        QJsonObject newparamObject1;
        newparamObject1["sid"] = QString("%1-surface").arg(effect.sampler2D().value().source());
        QJsonObject surfaceObject;
        surfaceObject["type"] = "2D";
        surfaceObject["init_from"] = effect.sampler2D().value().source();
        newparamObject1["surface"] = surfaceObject;

        profileObject["newparams"] = QJsonArray{ newparamObject1, newparamObject2 };

        QJsonObject textureObject;
        textureObject["texture"] = QString("%1-sampler").arg(effect.sampler2D().value().source());

        diffuseObject["texture"] = textureObject;
    } else {
        diffuseObject["color"] = QJsonArray{
            effect.phong().diffuse().redF(),
            effect.phong().diffuse().greenF(),
            effect.phong().diffuse().blueF(),
            effect.phong().diffuse().alphaF()
        };
    }

    QJsonObject shininessObject;
    QJsonObject floatObject;
    floatObject["sid"] = "shininess";
    floatObject["value"] = effect.phong().shininess();
    shininessObject["float"] = floatObject;

    phongObject["emission"] = emissionObject;
    phongObject["ambient"] = ambientObject;
    phongObject["diffuse"] = diffuseObject;
    phongObject["specular"] = specularObject;
    phongObject["shininess"] = shininessObject;

    techniqueObject["phong"] = phongObject;
    profileObject["technique"] = techniqueObject;
    effectObject["profile_COMMON"] = profileObject;

    libraryEffects.append(effectObject);
    root["library_effects"] = libraryEffects;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryMaterials(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_materials"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.materials().size(); i++) {
        const Material* material = collada.materials().values().at(i);
        writeColladaLibraryMaterial(*material, document, collada.materials().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryMaterial(const Material &material, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryMaterials = root["library_materials"].toArray();

    QJsonObject materialObject;
    materialObject["id"] = id;
    materialObject["name"] = material.name();

    QJsonObject instanceEffectObject;
    instanceEffectObject["url"] = material.instanceEffect().url();

    materialObject["instance_effect"] = instanceEffectObject;

    libraryMaterials.append(materialObject);
    root["library_materials"] = libraryMaterials;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryGeometries(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_geometries"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.geometries().size(); i++) {
        const Geometry* geometry = collada.geometries().values().at(i);
        writeColladaLibraryGeometry(*geometry, document, collada.geometries().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryGeometry(const Geometry &geometry, QJsonDocument &document, const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryGeometries = root["library_geometries"].toArray();

    QJsonObject geometryObject;
    geometryObject["id"] = id;
    geometryObject["name"] = id;

    QJsonObject meshObject = writeColladaLibraryGeometryMesh(document, geometry.mesh(), id);
    geometryObject["mesh"] = meshObject;

    libraryGeometries.append(geometryObject);
    root["library_geometries"] = libraryGeometries;
    document.setObject(root);
}

QJsonObject QCollada::JSON::writeColladaLibraryGeometryMesh(QJsonDocument &document, const Mesh &mesh, const QString &geometryId) {
    QJsonObject meshObject;

    QJsonArray sourceArray;
    for (int i = 0; i < mesh.sources().size(); i++) {
        QJsonObject sourceObject = writeColladaLibraryGeometryMeshSource(document, mesh.getSource(QString("#%1").arg(mesh.sources().at(i))), mesh.sources().at(i));
        sourceArray.append(sourceObject);
    }
    meshObject["sources"] = sourceArray;

    QJsonObject verticesObject = writeColladaLibraryGeometryMeshVertices(document, mesh.vertices(), mesh.triangles().first());
    meshObject["vertices"] = verticesObject;

    QJsonArray trianglesArray;
    for (int i = 0; i < mesh.triangles().size(); i++) {
        QJsonObject trianglesObject = writeColladaLibraryGeometryMeshTriangles(document, mesh.triangles().at(i));
        trianglesArray.append(trianglesObject);
    }
    meshObject["triangles"] = trianglesArray;

    return meshObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryGeometryMeshSource(QJsonDocument &document, const Source &source,
    const QString &sourceId) {
    QJsonObject sourceObject;
    sourceObject["id"] = sourceId;
    QJsonObject techniqueObject;

    QJsonObject accessorObject;
    accessorObject["source"] = QString("#%1").arg(sourceId);
    accessorObject["count"] = source.accessor().count();
    accessorObject["stride"] = source.accessor().stride();
    QJsonArray paramArray;
    for (int i = 0; i < source.accessor().params().count(); i++) {
        QJsonObject paramObject;
        paramObject["name"] = source.accessor().params().at(i).name;
        switch (source.accessor().params().at(i).type) {
            case Accessor::Param::FLOAT:
                paramObject["type"] = "float";
                break;
            case Accessor::Param::FLOAT4X4:
                paramObject["type"] = "float4x4";
                break;
            case Accessor::Param::NAME:
                paramObject["type"] = "name";
                break;
        }
        paramArray.append(paramObject);
    }
    accessorObject["params"] = paramArray;

    techniqueObject["accessor"] = accessorObject;

    const FloatSource* floatSource;
    const NameSource* nameSource;
    if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
        QJsonObject floatArrayObject;
        floatArrayObject["id"] = QString("%1-arr").arg(sourceId);
        floatArrayObject["count"] = floatSource->count();

        QJsonArray floatValues;
        for (float val : floatSource->data()) {
            floatValues.append(val);
        }
        floatArrayObject["value"] = floatValues;

        sourceObject["float_array"] = floatArrayObject;
    } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
        QJsonObject nameArrayObject;
        nameArrayObject["id"] = QString("%1-arr").arg(sourceId);
        nameArrayObject["count"] = nameSource->count();
        nameArrayObject["value"] = QJsonArray::fromStringList(nameSource->data());

        sourceObject["Name_array"] = nameArrayObject;
    }

    sourceObject["technique_common"] = techniqueObject;

    return sourceObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryGeometryMeshVertices(QJsonDocument &document, const Vertices &vertices, const Triangles &triangles) {
    QJsonObject verticesObject;
    verticesObject["id"] = triangles.inputs()[Triangles::Semantic::VERTEX].first.mid(1);

    QJsonArray inputArray;
    for (auto entry : vertices.inputs().asKeyValueRange()) {
        QJsonObject inputObject;
        switch (entry.first) {
            case Vertices::POSITION:
                inputObject["semantic"] = "POSITION";
                inputObject["source"] = entry.second;
                break;
        }
        inputArray.append(inputObject);
    }
    verticesObject["inputs"] = inputArray;

    return verticesObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryGeometryMeshTriangles(QJsonDocument &document,
    const Triangles &triangles) {
    QJsonObject trianglesObject;
    trianglesObject["material"] = triangles.material();
    trianglesObject["count"] = triangles.count();

    QJsonArray inputArray;
    for (auto entry : triangles.inputs().asKeyValueRange()) {
        QJsonObject inputObject;
        switch (entry.first) {
            case Triangles::VERTEX:
                inputObject["semantic"] = "VERTEX";
                break;
            case Triangles::NORMAL:
                inputObject["semantic"] = "NORMAL";
                break;
            case Triangles::TEXCOORD:
                inputObject["semantic"] = "TEXCOORD";
                break;
            case Triangles::COLOR:
                inputObject["semantic"] = "COLOR";
                break;
        }
        inputObject["source"] = entry.second.first;
        inputObject["offset"] = entry.second.second;

        inputArray.append(inputObject);
    }
    trianglesObject["inputs"] = inputArray;

    QJsonArray pValues;
    for (int val : triangles.p()) {
        pValues.append(val);
    }
    trianglesObject["p"] = pValues;

    return trianglesObject;
}

void QCollada::JSON::writeColladaLibraryAnimations(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_animations"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.animations().size(); i++) {
        const Animation* animation = collada.animations().values().at(i);
        writeColladaLibraryAnimation(*animation, document, collada.animations().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryAnimation(const Animation &animation, QJsonDocument &document,
    const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryAnimations = root["library_animations"].toArray();

    QJsonObject animationObject;
    animationObject["id"] = id;
    animationObject["name"] = id;

    QJsonArray sourceArray;
    for (int i = 0; i < animation.sources().size(); i++) {
        QJsonObject sourceObject = writeColladaLibraryAnimationSource(document, animation.getSource(QString("#%1").arg(animation.sources().at(i))), animation.sources().at(i));
        sourceArray.append(sourceObject);
    }
    animationObject["sources"] = sourceArray;

    QJsonObject samplerObject = writeColladaLibraryAnimationSampler(document, animation.sampler(), animation.channel());
    animationObject["sampler"] = samplerObject;

    QJsonObject channelObject;
    channelObject["source"] = animation.channel().source();
    channelObject["target"] = animation.channel().target();
    animationObject["channel"] = channelObject;

    libraryAnimations.append(animationObject);
    root["library_animations"] = libraryAnimations;
    document.setObject(root);
}

QJsonObject QCollada::JSON::writeColladaLibraryAnimationSource(QJsonDocument &document, const Source &source,
    const QString &sourceId) {
    QJsonObject sourceObject;
    sourceObject["id"] = sourceId;
    QJsonObject techniqueObject;

    QJsonObject accessorObject;
    accessorObject["source"] = QString("#%1").arg(sourceId);
    accessorObject["count"] = source.accessor().count();
    accessorObject["stride"] = source.accessor().stride();
    QJsonArray paramArray;
    for (int i = 0; i < source.accessor().params().count(); i++) {
        QJsonObject paramObject;
        paramObject["name"] = source.accessor().params().at(i).name;
        switch (source.accessor().params().at(i).type) {
            case Accessor::Param::FLOAT:
                paramObject["type"] = "float";
                break;
            case Accessor::Param::FLOAT4X4:
                paramObject["type"] = "float4x4";
                break;
            case Accessor::Param::NAME:
                paramObject["type"] = "name";
                break;
        }
        paramArray.append(paramObject);
    }
    accessorObject["params"] = paramArray;

    techniqueObject["accessor"] = accessorObject;

    const FloatSource* floatSource;
    const NameSource* nameSource;
    if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
        QJsonObject floatArrayObject;
        floatArrayObject["id"] = QString("%1-arr").arg(sourceId);
        floatArrayObject["count"] = floatSource->count();

        QJsonArray floatValues;
        for (float val : floatSource->data()) {
            floatValues.append(val);
        }
        floatArrayObject["value"] = floatValues;

        sourceObject["float_array"] = floatArrayObject;
    } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
        QJsonObject nameArrayObject;
        nameArrayObject["id"] = QString("%1-arr").arg(sourceId);
        nameArrayObject["count"] = nameSource->count();
        nameArrayObject["value"] = QJsonArray::fromStringList(nameSource->data());

        sourceObject["Name_array"] = nameArrayObject;
    }

    sourceObject["technique_common"] = techniqueObject;

    return sourceObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryAnimationSampler(QJsonDocument &document, const Sampler &sampler, const Channel &channel) {
    QJsonObject samplerObject;
    samplerObject["id"] = channel.source().mid(1);

    QJsonArray inputArray;
    for (auto entry : sampler.inputs().asKeyValueRange()) {
        QJsonObject inputObject;
        switch (entry.first) {
            case Sampler::INPUT:
                inputObject["semantic"] = "INPUT";
                break;
            case Sampler::OUTPUT:
                inputObject["semantic"] = "OUTPUT";
                break;
            case Sampler::INTERPOLATION:
                inputObject["semantic"] = "INTERPOLATION";
                break;
        }
        inputObject["source"] = entry.second;
        inputArray.append(inputObject);
    }
    samplerObject["inputs"] = inputArray;

    return samplerObject;
}

void QCollada::JSON::writeColladaLibraryAnimationClips(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_animation_clips"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.animationClips().size(); i++) {
        const AnimationClip* animationClip = collada.animationClips().values().at(i);
        writeColladaLibraryAnimationClip(*animationClip, document, collada.animationClips().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryAnimationClip(const AnimationClip &animationClip, QJsonDocument &document,
    const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryAnimationClips = root["library_animation_clips"].toArray();

    QJsonObject animationClipObject;
    animationClipObject["id"] = id;
    animationClipObject["name"] = animationClip.name();

    QJsonArray instanceAnimationArray;
    for (int i = 0; i < animationClip.instanceAnimations().size(); i++) {
        QJsonObject instanceAnimationObject;
        instanceAnimationObject["url"] = animationClip.instanceAnimations().at(i).url();

        instanceAnimationArray.append(instanceAnimationObject);
    }
    animationClipObject["instance_animations"] = instanceAnimationArray;

    libraryAnimationClips.append(animationClipObject);
    root["library_animation_clips"] = libraryAnimationClips;
    document.setObject(root);
}

void QCollada::JSON::writeColladaLibraryControllers(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_controllers"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.controllers().size(); i++) {
        const Controller* controller = collada.controllers().values().at(i);
        writeColladaLibraryController(*controller, document, collada.controllers().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryController(const Controller &controller, QJsonDocument &document,
    const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryControllers = root["library_controllers"].toArray();

    QJsonObject controllerObject;
    controllerObject["id"] = id;

    QJsonObject skinObject = writeColladaLibraryControllerSkin(document, controller.skin());
    controllerObject["skin"] = skinObject;

    libraryControllers.append(controllerObject);
    root["library_controllers"] = libraryControllers;
    document.setObject(root);
}

QJsonObject QCollada::JSON::writeColladaLibraryControllerSkin(QJsonDocument &document, const Skin &skin) {
    QJsonObject skinObject;
    skinObject["source"] = skin.source();

    QJsonArray bindShapeMatrixValues;
    for (int i = 0; i < 16; i++) {
        QVector4D row = skin.bindShapeMatrix().row(i/4);
        bindShapeMatrixValues.append(row[i % 4]);
    }
    skinObject["bind_shape_matrix"] = bindShapeMatrixValues;

    QJsonArray sourceArray;
    for (int i = 0; i < skin.sources().size(); i++) {
        QJsonObject sourceObject = writeColladaLibraryControllerSkinSource(document, skin.getSource(QString("#%1").arg(skin.sources().at(i))), skin.sources().at(i));
        sourceArray.append(sourceObject);
    }
    skinObject["sources"] = sourceArray;

    QJsonObject jointsObject = writeColladaLibraryControllerSkinJoints(document, skin.joints());
    skinObject["joints"] = jointsObject;

    QJsonObject vertexWeightsObject = writeColladaLibraryControllerSkinVertexWeights(document, skin.vertexWeights());
    skinObject["vertex_weights"] = vertexWeightsObject;

    return skinObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryControllerSkinSource(QJsonDocument &document, const Source &source,
    const QString &sourceId) {
    QJsonObject sourceObject;
    sourceObject["id"] = sourceId;
    QJsonObject techniqueObject;

    QJsonObject accessorObject;
    accessorObject["source"] = QString("#%1").arg(sourceId);
    accessorObject["count"] = source.accessor().count();
    accessorObject["stride"] = source.accessor().stride();
    QJsonArray paramArray;
    for (int i = 0; i < source.accessor().params().count(); i++) {
        QJsonObject paramObject;
        paramObject["name"] = source.accessor().params().at(i).name;
        switch (source.accessor().params().at(i).type) {
            case Accessor::Param::FLOAT:
                paramObject["type"] = "float";
                break;
            case Accessor::Param::FLOAT4X4:
                paramObject["type"] = "float4x4";
                break;
            case Accessor::Param::NAME:
                paramObject["type"] = "name";
                break;
        }
        paramArray.append(paramObject);
    }
    accessorObject["params"] = paramArray;

    techniqueObject["accessor"] = accessorObject;

    const FloatSource* floatSource;
    const NameSource* nameSource;
    if ((floatSource = dynamic_cast<const FloatSource*>(&source))) {
        QJsonObject floatArrayObject;
        floatArrayObject["id"] = QString("%1-arr").arg(sourceId);
        floatArrayObject["count"] = floatSource->count();

        QJsonArray floatValues;
        for (float val : floatSource->data()) {
            floatValues.append(val);
        }
        floatArrayObject["value"] = floatValues;

        sourceObject["float_array"] = floatArrayObject;
    } else if ((nameSource = dynamic_cast<const NameSource*>(&source))) {
        QJsonObject nameArrayObject;
        nameArrayObject["id"] = QString("%1-arr").arg(sourceId);
        nameArrayObject["count"] = nameSource->count();
        nameArrayObject["value"] = QJsonArray::fromStringList(nameSource->data());

        sourceObject["Name_array"] = nameArrayObject;
    }

    sourceObject["technique_common"] = techniqueObject;

    return sourceObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryControllerSkinJoints(QJsonDocument &document, const Joints &joints) {
    QJsonObject jointsObject;

    QJsonArray inputArray;
    for (auto entry : joints.inputs().asKeyValueRange()) {
        QJsonObject inputObject;
        switch (entry.first) {
            case Joints::JOINT:
                inputObject["semantic"] = "JOINT";
                break;
            case Joints::INV_BIND_MATRIX:
                inputObject["semantic"] = "INV_BIND_MATRIX";
                break;
        }
        inputObject["source"] = entry.second;
        inputArray.append(inputObject);
    }
    jointsObject["inputs"] = inputArray;

    return jointsObject;
}

QJsonObject QCollada::JSON::writeColladaLibraryControllerSkinVertexWeights(QJsonDocument &document,
    const VertexWeights &vertexWeights) {
    QJsonObject vertexWeightsObject;
    vertexWeightsObject["count"] = vertexWeights.count();

    QJsonArray inputArray;
    for (auto entry : vertexWeights.inputs().asKeyValueRange()) {
        QJsonObject inputObject;
        switch (entry.first) {
            case VertexWeights::JOINT:
                inputObject["semantic"] = "JOINT";
                break;
            case VertexWeights::WEIGHT:
                inputObject["semantic"] = "WEIGHT";
                break;
        }
        inputObject["source"] = entry.second.first;
        inputObject["offset"] = entry.second.second;

        inputArray.append(inputObject);
    }
    vertexWeightsObject["inputs"] = inputArray;

    QJsonArray vcountValues;
    for (int val : vertexWeights.vcount()) {
        vcountValues.append(val);
    }
    vertexWeightsObject["vcount"] = vcountValues;

    QJsonArray vValues;
    for (int val : vertexWeights.v()) {
        vValues.append(val);
    }
    vertexWeightsObject["v"] = vValues;

    return vertexWeightsObject;
}

void QCollada::JSON::writeColladaLibraryVisualScenes(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();
    root["library_visual_scenes"] = QJsonArray();
    document.setObject(root);

    for (int i = 0; i < collada.visualScenes().size(); i++) {
        const VisualScene* visualScene = collada.visualScenes().values().at(i);
        writeColladaLibraryVisualScene(*visualScene, document, collada.visualScenes().keys().at(i));
    }
}

void QCollada::JSON::writeColladaLibraryVisualScene(const VisualScene &visualScene, QJsonDocument &document,
    const QString &id) {
    QJsonObject root = document.object();
    QJsonArray libraryVisualScenes = root["library_visual_scenes"].toArray();

    QJsonObject visualSceneObject;
    visualSceneObject["id"] = id;

    QJsonArray nodeArray;
    for (int i = 0; i < visualScene.root()->children().size(); i++) {
        QJsonObject nodeObject = writeColladaLibraryVisualSceneNode(document, *visualScene.root()->children().at(i));
        nodeArray.append(nodeObject);
    }
    visualSceneObject["children"] = nodeArray;

    libraryVisualScenes.append(visualSceneObject);
    root["library_visual_scenes"] = libraryVisualScenes;
    document.setObject(root);
}

QJsonObject QCollada::JSON::writeColladaLibraryVisualSceneNode(QJsonDocument &document, const Node &node) {
    QJsonObject nodeObject;
    nodeObject["id"] = node.id();
    nodeObject["name"] = node.id();
    nodeObject["sid"] = node.sid();
    switch (node.type()) {
        case Node::NODE:
            nodeObject["type"] = "NODE";
            break;
        case Node::JOINT:
            nodeObject["type"] = "JOINT";
            break;
    }

    QJsonObject matrixObject;
    matrixObject["sid"] = "transform";
    QJsonArray transformValues;
    for (int i = 0; i < 16; i++) {
        QVector4D row = node.transform().row(i/4);
        transformValues.append(row[i % 4]);
    }
    matrixObject["value"] = transformValues;
    nodeObject["matrix"] = matrixObject;

    const InstanceCamera* instanceCamera;
    const InstanceLight* instanceLight;
    const InstanceGeometry* instanceGeometry;
    const InstanceController* instanceController;
    if ((instanceCamera = dynamic_cast<const InstanceCamera*>(node.item()))) {
        QJsonObject instanceCameraObject;
        instanceCameraObject["url"] = instanceCamera->url();
        nodeObject["instance_camera"] = instanceCameraObject;
    } else if ((instanceLight = dynamic_cast<const InstanceLight*>(node.item()))) {
        QJsonObject instanceLightObject;
        instanceLightObject["url"] = instanceLight->url();
        nodeObject["instance_light"] = instanceLightObject;
    } else if ((instanceGeometry = dynamic_cast<const InstanceGeometry*>(node.item()))) {
        QJsonObject instanceGeometryObject;
        instanceGeometryObject["url"] = instanceGeometry->url();

        if (!instanceGeometry->instanceMaterials().isEmpty()) {
            QJsonObject bindMaterialObject;
            QJsonObject techniqueObject;

            QJsonArray instanceMaterialArray;
            for (int i = 0; i < instanceGeometry->instanceMaterials().size(); i++) {
                QJsonObject instanceMaterialObject;
                instanceMaterialObject["symbol"] = instanceGeometry->instanceMaterials().at(i).symbol();
                instanceMaterialObject["target"] = instanceGeometry->instanceMaterials().at(i).target();
                instanceMaterialArray.append(instanceMaterialObject);
            }
            techniqueObject["instance_materials"] = instanceMaterialArray;
            bindMaterialObject["technique_common"] = techniqueObject;
            instanceGeometryObject["bind_material"] = bindMaterialObject;
        }
        nodeObject["instance_geometry"] = instanceGeometryObject;
    } else if ((instanceController = dynamic_cast<const InstanceController*>(node.item()))) {
        QJsonObject instanceControllerObject;
        instanceControllerObject["url"] = instanceController->url();
        instanceControllerObject["skeleton"] = instanceController->skeleton();

        if (!instanceController->instanceMaterials().isEmpty()) {
            QJsonObject bindMaterialObject;
            QJsonObject techniqueObject;

            QJsonArray instanceMaterialArray;
            for (int i = 0; i < instanceController->instanceMaterials().size(); i++) {
                QJsonObject instanceMaterialObject;
                instanceMaterialObject["symbol"] = instanceController->instanceMaterials().at(i).symbol();
                instanceMaterialObject["target"] = instanceController->instanceMaterials().at(i).target();
                instanceMaterialArray.append(instanceMaterialObject);
            }
            techniqueObject["instance_materials"] = instanceMaterialArray;
            bindMaterialObject["technique_common"] = techniqueObject;
            instanceControllerObject["bind_material"] = bindMaterialObject;
        }
        nodeObject["instance_controller"] = instanceControllerObject;
    }

    QJsonArray childArray;
    for (int i = 0; i < node.children().size(); i++) {
        QJsonObject childNodeObject = writeColladaLibraryVisualSceneNode(document, *node.children().at(i));
        childArray.append(childNodeObject);
    }
    nodeObject["children"] = childArray;

    return nodeObject;
}

void QCollada::JSON::writeColladaScene(const Collada &collada, QJsonDocument &document) {
    QJsonObject root = document.object();

    QJsonObject sceneObject;

    QJsonObject instanceVisualSceneObject;
    instanceVisualSceneObject["url"] = collada.scene()->instanceVisualScene().url();
    sceneObject["instance_visual_scene"] = instanceVisualSceneObject;

    root["scene"] = sceneObject;
    document.setObject(root);
}
