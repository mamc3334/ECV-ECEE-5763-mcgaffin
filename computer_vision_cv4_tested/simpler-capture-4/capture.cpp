/*
 *
 *  Example by Sam Siewert 
 *
 *  Created for OpenCV 4.x for Jetson Nano 2g, based upon
 *  https://docs.opencv.org/4.1.1
 *
 *  Tested with JetPack 4.6 which installs OpenCV 4.1.1
 *  (https://developer.nvidia.com/embedded/jetpack)
 *
 *  Based upon earlier simpler-capture examples created
 *  for OpenCV 2.x and 3.x (C and C++ mixed API) which show
 *  how to use OpenCV instead of lower level V4L2 API for the
 *  Linux UVC driver.
 *
 *  Verify your hardware and OS configuration with:
 *  1) lsusb
 *  2) ls -l /dev/video*
 *  3) dmesg | grep UVC
 *
 *  Note that OpenCV 4.x only supports the C++ API
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <iostream>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>

using namespace cv;
using namespace std;

// See www.asciitable.com
#define ESCAPE_KEY (27)
#define SYSTEM_ERROR (-1)

#define DURATION_BASED
#define DURATION_SEC 60.0f //get frames for 60 seconds

int main()
{
#ifdef DURATION_BASED
    unsigned int framecnt=0;
    struct timespec start_time;
    struct timespec curr_time;
    double time_elapsed;
#endif

    VideoCapture cam0(0);
    namedWindow("video_display");
    char winInput;

    if (!cam0.isOpened())
    {
        exit(SYSTEM_ERROR);
    }

    cam0.set(CAP_PROP_FRAME_WIDTH, 640);
    cam0.set(CAP_PROP_FRAME_HEIGHT, 480);

#ifdef DURATION_BASED
    clock_gettime(CLOCK_MONOTONIC, &start_time); 
#endif

    while (1)
    {
#ifdef DURATION_BASED
        clock_gettime(CLOCK_MONOTONIC, &curr_time);
        time_elapsed = (curr_time.tv_sec - start_time.tv_sec) + 
                        ((curr_time.tv_nsec - start_time.tv_nsec) / 1e9);

        if (time_elapsed > DURATION_SEC) break;
        framecnt++;
#endif
        Mat frame;
        cam0.read(frame);
        imshow("video_display", frame);

        if ((winInput = waitKey(2)) == ESCAPE_KEY)
        //if ((winInput = waitKey(0)) == ESCAPE_KEY)
        {
            break;
        }
        else if(winInput == 'n')
        {
            cout << "input " << winInput << " ignored" << endl;
        }
    }
#ifdef DURATION_BASED
    printf("Capture complete: %.3f seconds elapsed, %d frames captured\n", time_elapsed, framecnt);
    printf("Calculated frame rate: %.4f fps\n", (framecnt / time_elapsed));
#endif

    destroyWindow("video_display"); 
};
