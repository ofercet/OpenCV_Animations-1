//
//  canvas.cpp
//  OpenCV_Anim
//
//  Created by Alexander Graschenkov on 21.03.2021.
//


#include <iostream>
#include "canvas.hpp"

namespace ui {

void Canvas::tickAndDraw(cv::Mat &img, float dt) {
  int objIdx = 0;
  for (auto it = objects.cbegin(); it != objects.cend();) {
    std::cout << "[Canvas::tickAndDraw] object " << objIdx << ": " << it->first << std::endl;
    it->second->tickAndDraw(img, dt);
    if (it->second->getNeedToBeRemoved()) {
      std::cout << "[Canvas::tickAndDraw] removing: " << it->first << std::endl;
      it = objects.erase(it);
    } else {
      it++;
    }
    objIdx++;
  }
}

} // namespace ui
