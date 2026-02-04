//
//  main.cpp
//  OpenCV_Anim
//
//  Created by Alexander Graschenkov on 15.03.2021.
//

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include "anim/obj_drawable.hpp"
#include "anim/canvas.hpp"

using namespace std;
using namespace cv;
using namespace ui;

void addDetection(ui::Canvas &canvas) {
  std::cout << "[addDetection] begin" << std::endl;
  Rect2f detRect(100, 300, 300, 90);
  Color detColor(0.03, 0.78, 0.94);
  Color candColor(0.83, 0.03, 0.73);
  shared_ptr<Rectangle> uiRect = make_shared<Rectangle>();
  std::cout << "[addDetection] creating Rectangle" << std::endl;
  uiRect->rect = detRect;
  uiRect->borderColor = candColor;
  uiRect->borderWidth = 3;
  uiRect->borderOutside = 0;
  std::cout << "[addDetection] adding animators to Rectangle" << std::endl;
  uiRect->emplaceAnimator(&uiRect->cornerStrokePercent, 0.3f, 10)
  .setFrom(0.f)
  .setName("stroke_start")
  .setCurve(Bezier::easeInOut());
  uiRect->emplaceAnimator(&uiRect->cornerStrokePercent, 1.0f, 20).setDelay(80).setName("stroke_end").setCurve(Bezier::easeInOut());
  uiRect->emplaceAnimator(&uiRect->borderColor, detColor, 20).setDelay(80).setName("color");
  uiRect->emplaceAnimator(&uiRect->borderColor, detColor.alpha(0), 20).setDelay(150).setName("fade_out");
  uiRect->setAutoRemoveAfter(150+20);
  
  std::cout << "[addDetection] creating Text" << std::endl;
  shared_ptr<Text> uiText = make_shared<Text>();
  uiText->text = "Abandoned Object";
  uiText->backgroundColor = candColor;
  uiText->textColor = Color::white();
  uiText->pos = uiRect->rect.tl();
  uiText->textFill = 0;
  std::cout << "[addDetection] adding animators to Text" << std::endl;
  uiText->emplaceAnimator(&uiText->backgroundColor, detColor, 20).setName("color").setDelay(80);
  uiText->emplaceAnimator(&uiText->textFill, 1.0f, 20).setName("text fill").setDelay(80);
  uiText->emplaceAnimator(&uiText->textColor, uiText->textColor.alpha(0), 20).setDelay(150).setName("fade_out_text");
  
  std::cout << "[addDetection] adding objects to canvas" << std::endl;
  canvas.objects["rect_2"] = uiRect;
  canvas.objects["text_2"] = uiText;
  std::cout << "[addDetection] end" << std::endl;
}

int main(int argc, const char * argv[]) {
  // insert code here...
  std::cout << "Hello, World!\n";
  
  VideoCapture cap("/workspaces/OpenCV_Animations/dummy.avi"); // Use AVI format for dummy video
  Mat frame;
  shared_ptr<Rectangle> uiRect = make_shared<Rectangle>();
  uiRect->borderColor = Color::red();
  uiRect->borderWidth = 3;
  uiRect->rect = Rect(100, 100, 200, 150);
  uiRect->cornerStrokePercent = 0;
  
  float duration = 60;
  uiRect->emplaceAnimator(&uiRect->rect, Rect2f(500, 200, 400, 200), duration).setCurve(Bezier::easeInOut()).setName("Rect Anim");
  // почемуто второй способ не работает
  
  uiRect->emplaceAnimator(&uiRect->cornerStrokePercent, 1.0f, duration).setCurve(Bezier::easeInOut());//.setName("Stroke Anim");
  
  
  shared_ptr<Text> uiText = make_shared<Text>();
  uiText->text = "abandoned_object";
  uiText->backgroundColor = Color::red().alpha(0.5f);
  uiText->textColor = Color::white();
  uiText->pos = uiRect->rect.tl();
  uiText->emplaceAnimator(&uiText->pos, Point2f(500, 200), duration).setCurve(Bezier::easeOut()).setName("position");
  uiText->emplaceAnimator(&uiText->backgroundColor, uiText->backgroundColor.alpha(1.f), duration).setName("alpha");
  uiText->emplaceAnimator(&uiText->textFill, 1.0f, duration).setFrom(0).setName("text fill");
  
  Canvas canvas;
  canvas.objects["rect"] = uiRect;
  canvas.objects["text"] = uiText;
  
  bool pause = false;
  int frameIdx = 0;
  string savePath = "/Users/alex/Downloads/anim_test.mp4";
  VideoWriter writer;
  while (cap.read(frame)) {
//    if (savePath.length() && !writer.isOpened()) {
//      int fourcc = cv::VideoWriter::fourcc('a', 'v', 'c', '1');
//      writer.open(savePath, fourcc, 30, frame.size());
//    }
    std::cout << "Processing frame " << frameIdx << std::endl;
    if (frame.empty()) {
        std::cout << "Warning: empty frame encountered at index " << frameIdx << ", skipping.\n";
        continue;
    }
    frameIdx++;
    if (frameIdx == 120) {
      std::cout << "addDetection called at frame " << frameIdx << " (frame not empty)" << std::endl;
      addDetection(canvas);
    }
    canvas.tickAndDraw(frame);
    if (writer.isOpened()) {
      writer.write(frame);
    }
    imshow("img", frame);
    auto k = waitKey(pause ? 0 : 10);
    if ('q' == k) {
      break;
    } else if (' ' == k) {
      pause = !pause;
    }
  }
  
  writer.release();
  std::cout << "Video ended. Exiting cleanly.\n";
  // Do not use 'frame' after this point
  return 0;
}
