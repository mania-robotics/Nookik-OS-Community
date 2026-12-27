// SPDX-License-Identifier: MPL-2.0
#include <cmath>
#include <initializer_list>
#include "core/SkillRuntime.h"
#include <cassert>
// Which planet has the shortest year? A Mercury, B Venus, C Earth.
// A touch handler supplies the choice as 1, 2 or 3. Zero means no answer.
unsigned scoreMercury(unsigned choice) {
    return SkillRuntime::point(1, choice);
}
int main() {
    assert(scoreMercury(1) == 1);
    for (unsigned choice : {0u, 2u, 3u, 4u}) assert(scoreMercury(choice) == 0);
}
