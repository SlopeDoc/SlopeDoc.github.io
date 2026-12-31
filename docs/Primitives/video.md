---
title: Video and Webcam
---

Want to play a demo? Run a video!

```yaml title="deck.yaml"
- video: clip.mp4       # the file, relative to the data path
  at: vid
  scale: 0.5            # default size (default: 1)
  decode_width: 960     # decode at this width (default: the window width)
  loop: false           # stop at the last frame instead of restarting
  autoplay: false       # hold the first frame until clicked
  speed: 2              # playback speed
  stats: true           # show the decoding speed
```

Click the video to play or pause it.

A smaller video is faster to display. If you show it small on the slide, please set
`decode_width` accordingly. It does not change the size of the video on the slide. Set that size with
the [placement](../../placement/placement), like for any other screen primitive.

## Webcam

You can show your webcam on a slide, to record your talk with your face on it or to do a
live demo of an image effect:

```yaml title="deck.yaml"
- webcam: /dev/video0   # a live camera
  at: cam
  scale: 0.5            # default size (default: 1)
  width: 1280           # a resolution and a frame rate
  height: 720           # that your camera supports
  fps: 30
  input_format: mjpeg   # the image format of the camera
  stats: true           # show the decoding speed
```

You can change `scale`, `speed` and `stats` while the video plays. If you change another setting, the video starts again from the beginning.

## In C++

To control a video during the talk, create it in C++ and [register](../../deck/objects) it:

```c++ title="main.cpp"
auto v = Video::Add("clip.mp4");
deck.registerObject("clip", v);
```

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

??? note "```c++ Video::Add(std::string file, int decode_width = 0, bool loop = true, bool autoplay = true);```"
    - ```std::string file``` if relative then look in [data path](../../options).
    - ```int decode_width``` width at which the video is decoded, `0` for the window width.
    - ```bool loop``` restart at the end (default: true)
    - ```bool autoplay``` start playing as soon as the slide is reached
      (default: true). With `false`, the first frame stays until you click.

??? note "```c++ Webcam::Add(std::string device = \"/dev/video0\", int w = 1280, int h = 720, int fps = 30, std::string input_format = \"mjpeg\");```"
    - ```std::string device``` the camera device (v4l2).
    - ```int w, int h, int fps``` the resolution and frame rate asked from the camera.
    - ```std::string input_format``` usually `mjpeg` or `yuyv422`.

### Snapshots

You can read a frame from a video or a webcam. With
[`Image::updateImage`](../images#changing-an-image-while-the-talk-runs), you can then show
it as a still image while the slide runs:

```c++ title="main.cpp"
auto cam   = Webcam::Add();
auto still = Image::Blank(cam->decodedWidth(), cam->decodedHeight());

deck.registerObject("cam", cam);
deck.registerObject("still", still);
deck.registerObject("button", ImGuiWidgets::Add([cam, still]() {
    if (ImGui::Button("snapshot") && cam->saveFrame("/tmp/shot.png"))
        still->updateImage("/tmp/shot.png");
}, "camera"));
```

```yaml title="deck.yaml"
- object: cam
  at: cam
- object: still
  at: still
- object: button
```

The button is an [ImGui widget](../../live/params#custom-widgets), so it is only visible on its slide.

Add the image to the slide from the start. It is transparent until the first snapshot.

??? note "```c++ std::vector<unsigned char> framePixels() const;```"
    The current frame, as RGBA pixels with the first row at the top.

??? note "```c++ bool saveFrame(const std::string& file) const;```"
    Writes that frame to a png.
