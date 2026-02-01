object root 0 ROOT
transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
inherit_parent_scale 1
  object upper_torso 3 CONE
  params 0.666667 0 0 1 0.8
  material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.34202 -4.20075e-08 0.939692 0 0 -1 -4.47035e-08 0 0.939692 1.52895e-08 -0.34202 0 0 0 0 1 1 0 0 0 0 1.04 0 0 0 0 2.2 0 0 0 0 1
  inherit_parent_scale 1
    object lower_torso 3 CONE
    params 0.666667 0 0 1 0.9
    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
    transform 1 0 0 0 0 1 0 0 0 0 1 0 -4.47035e-08 1.2 0 1 1 0 0 0 0 -1 -5.96046e-08 0 0 5.96046e-08 -1 0 0 0 0 1 -0.9 0 0 0 0 1.82 0 0 0 0 1.88 0 0 0 0 1
    inherit_parent_scale 0
      object lower_abdomnen 3 CONE
      params 0.666667 0 0 1 0.8
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.1 0 1 -0.997564 -0.0697565 0 0 0.0697565 -0.997564 0 0 0 0 1 0 0 0 0 1 0.82 0 0 0 0 1 0 0 0 0 0.9 0 0 0 0 1
      inherit_parent_scale 0
        object left_upper_leg 3 CONE
        params 0.803922 0.498039 0.196078 1 0.8
        material 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 0.99 0.99 0.99 0.99 5
        transform 1 0 0 0 0 1 0 0 0 0 1 0 -1.49012e-08 0.5 -0.6 1 -0.999835 0.000936892 0.0181512 0 0.00156962 -0.990488 0.137586 0 0.0181074 0.137592 0.990324 0 0 0 0 1 0.76 0 0 0 0 2.26 0 0 0 0 0.78 0 0 0 0 1
        inherit_parent_scale 0
        joint 5 right_leg 0 0.3 0 2.08616e-07 -0.0871557 -0.996195 1.82515e-08 0.996195 -0.0871557 0
        joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 -1.49012e-08 0.5 -0.6 1
        joint_orig_rot -0.999835 0.000936892 0.0181512 0 0.00156962 -0.990488 0.137586 0 0.0181074 0.137592 0.990324 0 0 0 0 1
        joint_angles 0 0
          object left_knee 1 SPHERE
          params 0.666667 0 0 1
          material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.3 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.74 0 0 0 0 1 0 0 0 0 0.84 0 0 0 0 1
          inherit_parent_scale 0
          joint 8 right_knee 0 0 0 0.0871558 0 -0.996195 0 1 0 0
          joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.3 0 1
          joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
          joint_angles 0 0
            object Body53 3 CONE
            params 0.666667 0 0 1 0.7
            material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
            transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.2 -1 0 1 -0.970295 0.241922 3.87529e-08 0 -0.241922 -0.970295 -1.55429e-07 0 9.54792e-15 -1.15484e-07 1 0 0 0 0 1 0.72 0 0 0 0 1.64 0 0 0 0 0.78 0 0 0 0 1
            inherit_parent_scale 0
              object left_ankle 3 SPHERE
              params 0.745098 0 0 1
              material 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 0.6 0.6 0.6 0.6 10
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.9 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.58 0 0 0 0 0.66 0 0 0 0 0.62 0 0 0 0 1
              inherit_parent_scale 0
                object left_paw 3 CONE
                params 0.803922 0.498039 0.196078 1 0.7
                material 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 8
                transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.3 0 -1.49012e-08 1 -0.0348997 0.99939 1.56195e-08 0 -0.99939 -0.0348996 -2.75891e-09 0 -3.72529e-09 -1.67638e-08 1 0 0 0 0 1 0.66 0 0 0 0 0.4 0 0 0 0 0.58 0 0 0 0 1
                inherit_parent_scale 0
                  object left_toes 3 SPHERE
                  params 0.705882 0 0 1
                  material 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.2 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.48 0 0 0 0 0.76 0 0 0 0 0.5 0 0 0 0 1
                  inherit_parent_scale 0
                  endobject
                endobject
              endobject
            endobject
          endobject
        endobject
        object right_upper_leg 3 CONE
        params 0.803922 0.498039 0.196078 1 0.8
        material 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 5
        transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 0.5 0.6 1 -0.99757 -0.0695654 -0.00364799 0 0.0695656 -0.997577 6.32703e-05 0 -0.00364355 -0.000190612 0.999993 0 0 0 0 1 0.62 0 0 0 0 2.34 0 0 0 0 0.72 0 0 0 0 1
        inherit_parent_scale 0
        joint 6 left_leg 0 0.4 0 0.173648 0 -0.984808 0 1 0 0
        joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 0.5 0.6 1
        joint_orig_rot -0.99757 -0.0695654 -0.00364799 0 0.0695656 -0.997577 6.32703e-05 0 -0.00364355 -0.000190612 0.999993 0 0 0 0 1
        joint_angles 0 0
          object right_knee 1 SPHERE
          params 0.745098 0 0 1
          material 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.3 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.7 0 0 0 0 0.72 0 0 0 0 0.76 0 0 0 0 1
          inherit_parent_scale 0
          joint 7 left_knee 0 0 0 0.0871558 0 -0.996195 0 1 0 0
          joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -1.3 0 1
          joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
          joint_angles 0 0
            object right_lower_leg 1 CONE
            params 0.666667 0 0 1 0.7
            material 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
            transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 -0.9 0 1 0.990268 -0.139173 9.85075e-09 0 -0.139173 -0.990268 7.00917e-08 0 0 -7.07805e-08 -1 0 0 0 0 1 0.7 0 0 0 0 1.64 0 0 0 0 0.7 0 0 0 0 1
            inherit_parent_scale 0
              object Body65 1 SPHERE
              params 0.705882 0 0 1
              material 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0 1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.6 0 0 0 0 0.6 0 0 0 0 0.6 0 0 0 0 1
              inherit_parent_scale 0
                object right_paw 3 CONE
                params 0.803922 0.498039 0.196078 1 0.7
                material 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 5
                transform 1 0 0 0 0 1 0 0 0 0 1 0 0.3 0 -1.49012e-08 1 -0.0348995 -0.999391 0 0 0.999391 -0.0348995 0 0 0 0 1 0 0 0 0 1 0.54 0 0 0 0 0.34 0 0 0 0 0.62 0 0 0 0 1
                inherit_parent_scale 0
                  object Body68 3 SPHERE
                  params 0.705882 0 0 1
                  material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.7 0.7 0.7 0.7 10
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.48 0 0 0 0 0.68 0 0 0 0 0.52 0 0 0 0 1
                  inherit_parent_scale 0
                  endobject
                endobject
              endobject
            endobject
          endobject
        endobject
      endobject
    endobject
    object top_torso 3 CYLINDER
    params 0.666667 0 0 1
    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
    transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.8 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 0.6 0 0 0 0 2.18 0 0 0 0 1
    inherit_parent_scale 0
      object shoulders 3 CONE
      params 0.666667 0 0 1 0.5
      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
      transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.6 0 1 -1 -5.96046e-08 0 0 5.96046e-08 -1 0 0 0 0 1 0 0 0 0 1 1.06 0 0 0 0 0.6 0 0 0 0 2.18 0 0 0 0 1
      inherit_parent_scale 0
        object right_shoulder_joint 3 SPHERE
        params 0.666667 0 0 1
        material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
        transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.2 0.9 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.82 0 0 0 0 1.1 0 0 0 0 1.06 0 0 0 0 1
        inherit_parent_scale 0
        joint 1 left_shoulder_joint 0 0 0 0.173648 7.45058e-09 0.984808 -8.6592e-09 1 -6.03866e-09 1
        joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.2 0.9 1
        joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
        joint_angles 0 0
          object left_upper_arm 3 CONE
          params 0.666667 0 0 1 0.8
          material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.8 0.5 1 0.990268 -1.49012e-08 0.139173 0 0.0383613 0.961261 -0.272955 0 -0.133782 0.275637 0.951907 0 0 0 0 1 0.54 0 0 0 0 1.48 0 0 0 0 0.6 0 0 0 0 1
          inherit_parent_scale 0
            object left_arm_shiny_plate 1 CYLINDER
            params 0.803922 0.498039 0.196078 1
            material 0.6 0.6 0.6 0.6 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.8 5
            transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.58 0 0 0 0 0.8 0 0 0 0 0.46 0 0 0 0 1
            inherit_parent_scale 0
            endobject
            object left_elbow_joint 3 SPHERE
            params 0.705882 0 0 1
            material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
            transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.8 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.62 0 0 0 0 0.6 0 0 0 0 0.64 0 0 0 0 1
            inherit_parent_scale 0
            joint 0 left_elbow_join 0 0 0 1 0 0 0 0.0871559 -0.996195 1
            joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.8 0 1
            joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
            joint_angles 0 0
              object left_lower_arm 3 CONE
              params 0.666667 0 0 1 0.8
              material 0.4 0.4 0.4 1 0.8 0.8 0.8 1 0.3 0.3 0.3 1 20
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0.1 -0.8 -0.1 1 -0.994522 -0.103956 -0.0109262 0 0.104274 -0.979373 -0.173077 0 0.00729155 -0.173268 0.984848 0 0 0 0 1 0.58 0 0 0 0 1.4 0 0 0 0 0.58 0 0 0 0 1
              inherit_parent_scale 0
                object left_wrist 3 CYLINDER
                params 0.803922 0.498039 0.196078 1
                material 0.7 0.7 0.7 0.7 0.6 0.6 0.6 0.6 0.8 0.8 0.8 0.8 5
                transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.8 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.54 0 0 0 0 0.22 0 0 0 0 0.52 0 0 0 0 1
                inherit_parent_scale 0
                  object left_palm 1 SPHERE
                  params 0.666667 0 0 1
                  material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.2 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.52 0 0 0 0 0.38 0 0 0 0 0.56 0 0 0 0 1
                  inherit_parent_scale 0
                    object left_blaster 1 SPHERE
                    params 0 0.74902 1 1
                    material 0.7 0.7 0.7 0.7 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 5
                    transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.4 0 0 0 0 0.42 0 0 0 0 0.4 0 0 0 0 1
                    inherit_parent_scale 0
                    endobject
                    object left_thumb 1 BOX
                    params 0.666667 0 0 1
                    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.7 0.7 0.7 0.7 10
                    transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.2 -0.2 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.4 0 0 0 0 0.0999999 0 0 0 0 1
                    inherit_parent_scale 0
                    endobject
                    object left_fingers 1 BOX
                    params 0.666667 0 0 1
                    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
                    transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 0.2 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.0999999 0 0 0 0 0.58 0 0 0 0 0.4 0 0 0 0 1
                    inherit_parent_scale 0
                    endobject
                  endobject
                endobject
              endobject
            endobject
          endobject
        endobject
        object right_shoulder_joint 3 SPHERE
        params 0.666667 0 0 1
        material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
        transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.2 -0.9 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.84 0 0 0 0 1.08 0 0 0 0 0.96 0 0 0 0 1
        inherit_parent_scale 0
        joint 2 right_shoulder_joint 0 0 0 0.0871558 0 -0.996195 0 1 0 1
        joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.2 -0.9 1
        joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
        joint_angles 0 0
          object right_upper_arm 3 CONE
          params 0.666667 0 0 1 0.8
          material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0.7 -0.7 -0.2 1 0.531325 0.802443 0.271622 0 -0.843464 0.531024 0.0811309 0 -0.0791347 -0.27221 0.958979 0 0 0 0 1 0.48 0 0 0 0 2.02 0 0 0 0 0.6 0 0 0 0 1
          inherit_parent_scale 0
            object right_shiny_plate 2 CYLINDER
            params 0.803922 0.498039 0.196078 1
            material 0.7 0.7 0.7 0.7 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 5
            transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.54 0 0 0 0 0.9 0 0 0 0 0.4 0 0 0 0 1
            inherit_parent_scale 0
              object right_elbow 3 SPHERE
              params 0.666667 0 0 1
              material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.5 0 0 0 0 0.48 0 0 0 0 0.52 0 0 0 0 1
              inherit_parent_scale 0
              joint 3 right_elbow_joint 0 0 0 1 0 0 0 0.173648 0.984808 1
              joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0 -1 0 1
              joint_orig_rot 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1
              joint_angles 0 0
                object right_lower_arm 3 CONE
                params 0.666667 0 0 1 0.6
                material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
                transform 1 0 0 0 0 1 0 0 0 0 1 0 0.4 -0.5 1.49012e-08 1 -0.78801 -0.615661 0 0 0.615661 -0.78801 0 0 0 0 1 0 0 0 0 1 0.48 0 0 0 0 1.42 0 0 0 0 0.62 0 0 0 0 1
                inherit_parent_scale 0
                  object right_wrist 3 CYLINDER
                  params 0.803922 0.498039 0.196078 1
                  material 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 10
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.8 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.4 0 0 0 0 -0.16 0 0 0 0 0.48 0 0 0 0 1
                  inherit_parent_scale 0
                    object right_palm 3 SPHERE
                    params 0.666667 0 0 1
                    material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 10
                    transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.4 0 0 0 0 0.34 0 0 0 0 0.44 0 0 0 0 1
                    inherit_parent_scale 0
                      object right_blaster 3 SPHERE
                      params 0 0.74902 1 1
                      material 0.9 0.9 0.9 0.9 0.8 0.8 0.8 0.8 0.99 0.99 0.99 0.99 3
                      transform 1 0 0 0 0 1 0 0 0 0 1 0 0 -0.1 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.22 0 0 0 0 0.22 0 0 0 0 0.22 0 0 0 0 1
                      inherit_parent_scale 0
                      endobject
                      object right_thumb 1 CONE
                      params 0.666667 0 0 1 0.7
                      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.7 0.7 0.7 0.7 7
                      transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.2 -1.49012e-08 0.2 1 0.353623 0.612946 0.706575 0 -0.925076 0.117314 0.36121 0 0.138511 -0.781367 0.608507 0 0 0 0 1 0.14 0 0 0 0 0.32 0 0 0 0 0.12 0 0 0 0 1
                      inherit_parent_scale 0
                      endobject
                      object right_fingers 3 CONE
                      params 0.666667 0 0 1 0.8
                      material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.7 0.7 0.7 0.7 8
                      transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.2 0 -0.1 1 -0.279562 0.947961 -0.152366 0 -0.897363 -0.314411 -0.309654 0 -0.341445 0.0501604 0.938563 0 0 0 0 1 0.18 0 0 0 0 0.48 0 0 0 0 0.4 0 0 0 0 1
                      inherit_parent_scale 0
                      endobject
                    endobject
                  endobject
                endobject
              endobject
            endobject
          endobject
        endobject
        object neck 3 CONE
        params 0.745098 0 0 1 0.4
        material 0.4 0.4 0.4 0.4 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 5
        transform 1 0 0 0 0 1 0 0 0 0 1 0 0 0.4 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.56 0 0 0 0 0.28 0 0 0 0 1.16 0 0 0 0 1
        inherit_parent_scale 0
          object lower_face 3 CONE
          params 0.666667 0 0 1 0.7
          material 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 0.7 0.7 0.7 0.7 10
          transform 1 0 0 0 0 1 0 0 0 0 1 0 0.1 0.2 -1.0287e-07 1 -0.990268 0.139173 0 0 -0.139173 -0.990268 0 0 0 0 1 0 0 0 0 1 0.84 0 0 0 0 0.4 0 0 0 0 0.8 0 0 0 0 1
          inherit_parent_scale 0
          joint 4 3 0 0 0 0.0871558 0 -0.996195 0 1 0 1
          joint_orig_trans 1 0 0 0 0 1 0 0 0 0 1 0 0.1 0.2 -1.0287e-07 1
          joint_orig_rot -0.990268 0.139173 0 0 -0.139173 -0.990268 0 0 0 0 1 0 0 0 0 1
          joint_angles 0 0
            object middle_face 3 CONE
            params 0.705882 0 0 1 0.85
            material 0.5 0.5 0.5 0.5 0.6 0.6 0.6 0.6 0.7 0.7 0.7 0.7 10
            transform 1 0 0 0 0 1 0 0 0 0 1 0 0.0342021 -0.4 -0.00603092 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 1.04 0 0 0 0 0.44 0 0 0 0 0.98 0 0 0 0 1
            inherit_parent_scale 0
              object top_face 3 SPHERE
              params 0.666667 0 0 1
              material 0.6 0.6 0.6 0.6 0.6 0.6 0.6 0.6 0.7 0.7 0.7 0.7 10
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0.0473254 -0.200867 0.0123917 1 0.274275 -0.951773 -0.137474 0 0.514643 0.266037 -0.815087 0 0.812352 0.152807 0.562792 0 0 0 0 1 1.14 0 0 0 0 0.98 0 0 0 0 1.04 0 0 0 0 1
              inherit_parent_scale 0
                object side_top_plate_1 3 CYLINDER
                params 0.803922 0.498039 0.196078 1
                material 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 10
                transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.0707865 -0.306366 -0.201139 1 -0.0801434 -0.45539 -0.886678 0 -0.970409 0.238923 -0.0349971 0 0.227784 0.857634 -0.461062 0 0 0 0 1 0.36 0 0 0 0 0.52 0 0 0 0 0.34 0 0 0 0 1
                inherit_parent_scale 0
                  object Body158 1 BOX
                  params 1 1 1 1
                  material 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 5
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0.20924 0.196589 0.271581 1 1 0 0 0 0 0.990268 -0.139173 0 0 0.139173 0.990268 0 0 0 0 1 0.18 0 0 0 0 0.08 0 0 0 0 0.2 0 0 0 0 1
                  inherit_parent_scale 0
                  endobject
                endobject
                object side_top_plate_2 3 CYLINDER
                params 0.803922 0.498039 0.196078 1
                material 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 10
                transform 1 0 0 0 0 1 0 0 0 0 1 0 0.0292133 -0.106366 -0.501139 1 -0.103956 -0.989074 -0.104528 0 0.994522 -0.104528 0 0 -0.0109262 -0.103956 0.994522 0 0 0 0 1 0.3 0 0 0 0 0.38 0 0 0 0 0.2 0 0 0 0 1
                inherit_parent_scale 0
                  object Body161 1 BOX
                  params 1 1 1 1
                  material 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 10
                  transform 1 0 0 0 0 1 0 0 0 0 1 0 0.27657 -0.274594 0.270339 1 0.766044 5.24831e-09 0.642788 0 -3.72529e-09 1 1.11759e-08 0 -0.642788 4.59167e-10 0.766044 0 0 0 0 1 0.22 0 0 0 0 0.06 0 0 0 0 0.28 0 0 0 0 1
                  inherit_parent_scale 0
                  endobject
                endobject
              endobject
            endobject
            object lower_face_plate 3 CONE
            params 0.803922 0.498039 0.196078 1 0.5
            material 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 5
            transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.265798 -0.0999999 -0.00603092 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.34 0 0 0 0 0.3 0 0 0 0 0.6 0 0 0 0 1
            inherit_parent_scale 0
              object middle_face_plate 3 CONE
              params 0.803922 0.498039 0.196078 1 0.8
              material 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.8 0.9 0.9 0.9 0.9 10
              transform 1 0 0 0 0 1 0 0 0 0 1 0 0.134653 -0.262035 -0.047678 1 -0.766442 -0.00979722 0.642238 0 -0.000668567 0.999896 0.0144553 0 -0.642313 0.0106498 -0.766368 0 0 0 0 1 0.9 0 0 0 0 0.38 0 0 0 0 0.7 0 0 0 0 1
              inherit_parent_scale 0
              endobject
            endobject
          endobject
        endobject
      endobject
      object Body75 3 SPHERE
      params 0 0.74902 1 1
      material 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 0.9 2
      transform 1 0 0 0 0 1 0 0 0 0 1 0 -0.1 0 0 1 1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1 0.9 0 0 0 0 0.9 0 0 0 0 0.88 0 0 0 0 1
      inherit_parent_scale 0
      endobject
    endobject
  endobject
endobject
