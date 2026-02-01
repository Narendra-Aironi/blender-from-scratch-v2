object root 0 ROOT
transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
inherit_parent_scale 1
  object main_body 1 BOX
  params 1 1 1 1
  material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1.2 0 0 0 0 1 0 0 0 0 1.4 0 0 0 0 1
  inherit_parent_scale 1
    object right_wing 1 BOX
    params 0.901961 0.901961 0.901961 1
    material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
    transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.6 0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.2 0 0 0 0 0.9 0 0 0 0 1.1 0 0 0 0 1
    inherit_parent_scale 0
      object head 1 BOX
      params 0.941176 0.941176 0.941176 1
      material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
      transform 1 0 0 0 0 1 0 0 0 0 1 0 0.6 0.6 0.7 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.7 0 0 0 0 0.8 0 0 0 0 0.7 0 0 0 0 1
      inherit_parent_scale 0
        object right_eye 1 BOX
        params 0 0 0 1
        material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
        transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.2 0.2 0.3 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.1 0 0 0 0 0.0999999 0 0 0 0 0.2 0 0 0 0 1
        inherit_parent_scale 0
        endobject
        object left_eye 1 BOX
        params 0 0 0 1
        material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
        transform 1 0 0 0 0 1 0 0 0 0 1 0 0.2 0.2 0.3 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.2 0 0 0 0 1
        inherit_parent_scale 0
        endobject
        object beak 1 BOX
        params 0.866667 0.760784 0.321569 1
        material 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 0.7 0.7 0.7 0.7 10
        transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.49012e-08 0.5 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.6 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
        inherit_parent_scale 0
          object mouth 1 BOX
          params 0.847059 0.356863 0.356863 1
          material 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 0.6 0.6 0.6 0.6 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.2 -0.2 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.2 0 0 0 0 0.3 0 0 0 0 0.5 0 0 0 0 1
          inherit_parent_scale 0
          endobject
        endobject
      endobject
    endobject
    object left_wing 1 BOX
    params 0.901961 0.901961 0.901961 1
    material 0.5 0.5 0.5 1 0.5 0.5 0.5 1 0.5 0.5 0.5 1 20
    transform 1 0 0 0 0 1 0 0 0 0 1 0 0.6 0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.2 0 0 0 0 0.9 0 0 0 0 1.1 0 0 0 0 1
    inherit_parent_scale 0
    endobject
    object right_leg 1 BOX
    params 0.866667 0.760784 0.321569 1
    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
    transform 1 0 0 0 0 1 0 0 0 0 1 0 0.3 -0.7 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.9 0 0 0 0 0.0999999 0 0 0 0 1
    inherit_parent_scale 0
      object Body30 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 1.49012e-08 -0.4 0.2 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
      object Body32 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 -0.4 0.2 1 0.883306 0.00329216 0.468786 0 0.000123926 0.999974 -0.00725601 0 -0.468798 0.00646736 0.883282 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
      object Body30 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 0.1 -0.4 0.2 1 0.866026 0 -0.5 0 0 1 0 0 0.5 0 0.866026 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
    endobject
    object left_leg 1 BOX
    params 0.866667 0.760784 0.321569 1
    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
    transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.3 -0.7 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.9 0 0 0 0 0.0999999 0 0 0 0 1
    inherit_parent_scale 0
      object Body30 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 1.49012e-08 -0.4 0.2 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
      object Body32 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 -0.4 0.2 1 0.883306 0.00329216 0.468786 0 0.000123926 0.999974 -0.00725601 0 -0.468798 0.00646736 0.883282 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
      object Body30 1 BOX
      params 0.866667 0.760784 0.321569 1
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 0.1 -0.4 0.2 1 0.866026 0 -0.5 0 0 1 0 0 0.5 0 0.866026 0 0 0 0 1 0.0999999 0 0 0 0 0.0999999 0 0 0 0 0.4 0 0 0 0 1
      inherit_parent_scale 0
      endobject
    endobject
  endobject
endobject
