// Publish one thin box in a GeoModel world and convert it to a surface
#include "Acts/Geometry/GeometryContext.hpp"
#include "ActsPlugins/GeoModel/GeoModelDetectorObjectFactory.hpp"
#include "ActsPlugins/GeoModel/GeoModelTree.hpp"

#include <iostream>

#include <GeoModelKernel/GeoBox.h>
#include <GeoModelKernel/GeoElement.h>
#include <GeoModelKernel/GeoFullPhysVol.h>
#include <GeoModelKernel/GeoLogVol.h>
#include <GeoModelKernel/GeoMaterial.h>
#include <GeoModelKernel/GeoNameTag.h>
#include <GeoModelKernel/GeoPhysVol.h>
#include <GeoModelKernel/GeoTransform.h>

int main() {
  auto* hydrogen = new GeoElement("Hydrogen", "H", 1., 1.008);
  auto* vacuum = new GeoMaterial("vacuum", 1e-10);
  vacuum->add(hydrogen, 1.);
  vacuum->lock();
  auto* world = new GeoPhysVol(
      new GeoLogVol("world", new GeoBox(1000., 1000., 1000.), vacuum));
  auto* sensor = new GeoFullPhysVol(
      new GeoLogVol("sensor", new GeoBox(100., 50., 1.), vacuum));
  world->add(new GeoNameTag("sensor"));
  world->add(new GeoTransform(GeoTrf::Translate3D(0., 0., 500.)));
  world->add(sensor);

  ActsPlugins::GeoModelTree tree;
  tree.worldVolume = world;
  ActsPlugins::GeoModelTree::VolumePublisher::VolumeMap_t published;
  published.emplace("sensor", sensor);
  tree.publisher->publishVolumes("Test", std::move(published));

  ActsPlugins::GeoModelDetectorObjectFactory::Config cfg;
  ActsPlugins::GeoModelDetectorObjectFactory factory{cfg};
  ActsPlugins::GeoModelDetectorObjectFactory::Cache cache;
  ActsPlugins::GeoModelDetectorObjectFactory::Options options;
  options.queries = {"Test"};
  auto gctx = Acts::GeometryContext::dangerouslyDefaultConstruct();
  factory.construct(cache, gctx, tree, options);

  if (cache.sensitiveSurfaces.size() != 1) {
    std::cerr << "expected one surface, got " << cache.sensitiveSurfaces.size()
              << std::endl;
    return 1;
  }
  const auto& surface = std::get<1>(cache.sensitiveSurfaces.front());
  std::cout << "surface at z = " << surface->center(gctx).z() << std::endl;
  return surface->center(gctx).z() == 500. ? 0 : 1;
}
