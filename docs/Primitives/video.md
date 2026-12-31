---
title: Video and Webcam
---

Want to play a demo? Run a video! Unlike Gifs, videos are streamed using ```ffmpeg``` to avoid excessive memory usage.

=== "C++"

    ```c++ title="main.cpp"
    #include "slope.h"
    using namespace slope;

    Slideshow show;

    int main(int argc, char** argv) {
        show.init("video_demo", argc, argv);
        show << Video::Add("clip.mp4")->at(CENTER);
        show.run();
        return 0;
    }
    ```

=== "Deck format"

    ```yaml title="deck.yaml"
    slides:
      - frame:
          - video: clip.mp4
            at: screen
    ```

### Builder

!!! note "```c++ Video::Add(std::string file, int decode_width = 0, bool loop = true, bool autoplay = true);```"
    - ```std::string file``` if relative then look in [data path](../../options).
    - ```int decode_width``` width at which the video is decoded, `0` for the window width.
    - ```bool loop``` restart at the end (default: true)
    - ```bool autoplay``` start playing as soon as the slide is reached
      (default: true). With `false`, the first frame stays until you click.


## Playing, pausing, speed

Click the video to play or pause it.

```c++
v->play();
v->pause();
v->togglePlay();
bool running = v->isPlaying();
```

The speed is a function called every frame, so you can control it live with a
[tunable parameter](../../live/params):

```c++
auto speed = Params::Add("video/speed", 1., 0., 3.);
v->speed = [speed] { return (scalar)speed; };
```

A smaller video is faster to display. If you show it small on the slide, please set
`decode_width` accordingly.

```c++
auto small = Video::Add("clip.mp4", 640);
```

`decode_width` does not change the size of the video on the slide. Set that size with
the [placement](../../placement/absolute) and `StateInSlide`, like for any other screen
primitive.

## Webcam

You can show your webcam on a slide, to record your talk with your face on it or to do a
live demo of an image effect:

=== "C++"

    ```c++
    show << Webcam::Add()->at(CENTER);
    ```

=== "Deck format"

    ```yaml title="deck.yaml"
    - webcam: /dev/video0
      at: cam
      width: 1280
      height: 720
      fps: 30
    ```

### Builder

!!! note "```c++ Webcam::Add(std::string device = \"/dev/video0\", int w = 1280, int h = 720, int fps = 30, std::string input_format = \"mjpeg\");```"
    - ```std::string device``` the camera device (v4l2).
    - ```int w, int h, int fps``` the resolution and frame rate asked from the camera.
    - ```std::string input_format``` usually `mjpeg` or `yuyv422`.

## Snapshots

You can read a frame from a video or a webcam. With
[`Image::updateImage`](../images#changing-an-image-while-the-talk-runs), you can then show
it as a still image while the slide runs:

```c++
auto cam   = Webcam::Add();
auto still = Image::Blank(cam->decodedWidth(), cam->decodedHeight());

show << cam->at("cam")
     << still->at("still")
     << ImGuiWidgets::Add([cam, still]() {
            if (ImGui::Button("snapshot") && cam->saveFrame("/tmp/shot.png"))
                still->updateImage("/tmp/shot.png");
        }, "camera");
```

Put the button in an [ImGui widget](../../live/params#custom-widgets), not in the `updater` of
the camera. The widget creates its own window, and it is a primitive like any other, so
the button is only visible on its slide.

Add the `Image` to the slide from the start, transparent. You cannot add a primitive
when the button is pressed, because the show is already running. The snapshot only
fills the existing image.

!!! note "```c++ std::vector<unsigned char> framePixels() const;```"
    The current frame, as RGBA pixels with the first row at the top.

!!! note "```c++ bool saveFrame(const std::string& file) const;```"
    Writes that frame to a png.

## Deck format

```yaml
- video: clip.mp4       # streamed from disk, one ffmpeg pipe
  at: vid
  scale: 0.5            # default size (default: 1)
  decode_width: 960     # decode at this width (default: the window width)
  loop: false           # stop at the last frame instead of restarting
  autoplay: false       # hold the first frame until clicked
  speed: 2              # playback speed
  stats: true           # overlay the decode counters
```

```yaml
- webcam: /dev/video0   # a live camera
  at: cam
  scale: 0.5            # default size (default: 1)
  width: 1280           # the mode to open the device in, it is
  height: 720           # told and not probed
  fps: 30
  input_format: mjpeg   # the device's pixel format
  stats: true           # overlay the decode counters
```

Changing `scale`, `speed` or `stats` does not restart the video. Changing
`decode_width`, or the resolution, frame rate or format of a camera, restarts it.
