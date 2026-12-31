---
title: Images and Gifs
---

The most basic screen primitives: a still picture, and a short animated one.

```yaml title="deck.yaml"
- image: figure.png     # the file, relative to the data path
  at: fig               # a label, by default the name of the file
  scale: 0.5            # default size (default: 1)
- gif: puppy_dance.gif
  at: puppy
  fps: 10               # playback speed (default: 10)
  scale: 0.5            # default size (default: 1)
  loop: false           # stop on the last frame instead of restarting
```

`scale` sets the size of the image itself. To change its size on one slide, with an
animation between steps, use `zoom` (see the [deck format](../../deck/deck_format#state)).

A gif is played like a [video](../video), so a long one does not fill the memory.

## In C++

??? note "```c++ Image::Add(std::string path, float scale);```"
    - ```std::string path``` if relative then look in [data path](../../options).
    - ```float scale``` image scale

??? note "```c++ Gif::Add(std::string path, int fps, float scale, bool loop); ```"
    - ```std::string path``` if relative then look in [data path](../../options).
    - ```int fps``` speed at which the gif is played (default: 10 fps)
    - ```float scale``` gif scale
    - ```bool loop``` does the gif repeat (default: true)

### Changing an image while the talk runs

An image is usually read once from a file, but you can replace its pixels at any
time.

For a live demo, you can also create an empty image and fill it later:

```c++ title="main.cpp"
// on the slide from the start, transparent until something fills it
auto still = Image::Blank(1280, 720);
deck.registerObject("still", still);
```

```c++
still->updateImage("/tmp/shot.png");        // from a file
still->updateImage(pixels.data(), w, h);    // from RGBA pixels, first row on top
```

??? note "```c++ void updateImage(const unsigned char* rgba, int w, int h);```"
    Replaces the pixels, given as RGBA with the first row at the top. The size can
    change from one call to the next. A null pointer makes the image transparent.
