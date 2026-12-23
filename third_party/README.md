# Third-party code

Do not edit these files by hand.

## glad

Loads the OpenGL 3.3 functions from the graphics driver. Generated with
[glad](https://github.com/Dav1dde/glad) 2.0.8. To generate it again:

```bash
python3 -m pip install glad2==2.0.8
python3 -m glad --api gl:core=3.3 --extensions '' \
  --out-path third_party/glad --reproducible c
```
