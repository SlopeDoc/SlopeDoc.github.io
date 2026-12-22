---
title: Images and Gifs
---

The most basic screen primitives: a still picture, and a short animated one.

## Images

```c++
show << Image::Add("slope_logo.png");
```

### Builder

!!! note "```c++ Image::Add(std::string path, float scale);```"
    - ```std::string path``` if relative then look in [data path](../../options).
    - ```float scale``` image scale

### Changing an image while the talk runs

An image is usually read once from a file, but you can replace its pixels at any
time.

For a live demo, you can also create an empty image and fill it later:

```c++
// on the slide from the start, transparent until something fills it
auto still = Image::Blank(1280, 720);

show << still->at("still");
```

```c++
still->updateImage("/tmp/shot.png");        // from a file
still->updateImage(pixels.data(), w, h);    // from RGBA pixels, first row on top
```

!!! note "```c++ void updateImage(const unsigned char* rgba, int w, int h);```"
    Replaces the pixels, given as RGBA with the first row at the top. The size can
    change from one call to the next. A null pointer makes the image transparent.


## Gifs

```c++
show << Gif::Add("puppy_dance.gif");
```

### Builder

??? note "```c++ Gif::Add(std::string path, int fps, float scale, bool loop); ```"
    - ```std::string path``` if relative then look in [data path](../../options).
    - ```int fps``` speed at which the gif is played (default: 10 fps)
    - ```float scale``` gif scale
    - ```bool loop``` does the gif repeat (default: true)

!!! warning "Warning"
    Slope splits a gif into images, stores them in the cache and shows them one after
    the other, which can take a lot of space. For anything longer than a few seconds,
    use a [Video](../video) instead, which does not keep every frame in memory.

See the [deck format](../../deck/deck_format) for the placement keys.

## Deck format

```yaml
- image: figure.png     # the file, relative to the data path
  at: fig               # placement, defaults to a label from the filename
  scale: 0.5            # default size (default: 1)
```

```yaml
- gif: puppy_dance.gif  # every frame held as a texture
  at: puppy
  fps: 10               # playback speed (default: 10)
  scale: 0.5            # default size (default: 1)
  loop: false           # stop on the last frame instead of restarting
```

`scale` sets the size of the image itself. To change its size on one slide, with an
animation between steps, use `zoom` (see the [deck format](../../deck/deck_format)).
