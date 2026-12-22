---
title: Transforms
---
The object to scene transform can be set with:
``` c++ 
    
    auto M = Mesh::Add("bunny.obj");
    M->localTransform = Transform::ScalePositionRotate(...);
```

To give an object a different transform on each slide, use the ```at``` method:
``` c++ 
    show << M->at(vec(1,1,1)) // same as at(Transform::Translation(x));
    show << inNextFrame << M->at(vec(-1,-1,-1)); // will transition between transforms
```

### Persistent transform and live editing

As for [persistent 2D positions](../../placement/persistant_placement), give a label to the transform to edit it live:
``` c++
   show << M->at("bunny");
```
Then press ```t``` to move the object with gizmos.

Here is the transition between two slides with different persistent transforms:
<video src="../../static/guizmos.mp4" muted autoplay loop controls width="100%" >
</video>


### Builders

!!! note "```Transform Translation(const vec& x)```"
!!! note "```Transform AxisAngle(scalar th, vec x)```"
!!! note "```Transform Scale(const vec& x)```"
!!! note "```Transform Scale(scalar s)```"
!!! note "```Transform ScalePositionRotate(const vec& s,const vec& p,vec axis,scalar th)```"
!!! note "```Transform ScalePositionRotate(const vec& s,const vec& p,const mat& R) ```"
     
