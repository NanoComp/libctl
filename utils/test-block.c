#include <math.h>
#include <stdio.h>

#include "ctlgeom.h"

/* Check the closed face and the closest representable point outside it,
   both directly and through the bounding-box filter used by Meep. */
static int check_face(double center, double face) {
  vector3 e1 = {1, 0, 0}, e2 = {0, 1, 0}, e3 = {0, 0, 1};
  vector3 size = {0.05, 1.8, 0.17}, origin = {center, 0, 0};
  geometric_object block = make_block(NULL, origin, e1, e2, e3, size);
  geometric_object_list objects = {1, &block};
  geom_box bounds = {{-1, -1, -1}, {1, 1, 1}};
  geom_box_tree tree = create_geom_box_tree0(objects, bounds);
  vector3 p = {face, 0, 0};
  int index;
  int direct = point_in_fixed_objectp(p, block);
  int found = geom_tree_search(p, tree, &index) != NULL;
  p.x = nextafter(face, face > center ? INFINITY : -INFINITY);
  int outside = !point_in_fixed_objectp(p, block) && !geom_tree_search(p, tree, &index);
  destroy_geom_box_tree(tree);
  geometric_object_destroy(block);
  if (direct && found && outside) return 0;
  fprintf(stderr, "center=%g face=%g direct=%d tree=%d outside=%d\n", center, face, direct,
          found, outside);
  return 1;
}

int main(void) {
  geom_initialize();
  /* Touching blocks from NanoComp/meep#3357. */
  int failures = check_face(-0.875, -0.85);
  failures += check_face(-0.825, -0.85);
  /* Computing the upper bound as lower bound + width rounds inward here. */
  failures += check_face(-0.52, -0.495);
  return failures != 0;
}
