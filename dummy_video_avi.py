import cv2
import numpy as np

width, height = 640, 480
frames = 180

out = cv2.VideoWriter('dummy.avi', cv2.VideoWriter_fourcc(*'XVID'), 30, (width, height))

for i in range(frames):
    img = np.zeros((height, width, 3), dtype=np.uint8)
    cv2.putText(img, f'Dummy Frame {i+1}', (50, 240), cv2.FONT_HERSHEY_SIMPLEX, 1.5, (255,255,255), 3)
    cv2.rectangle(img, (50+i*3%width, 100), (150+i*3%width, 300), (0,255,0), 2)
    out.write(img)

out.release()
print('dummy.avi generated.')
