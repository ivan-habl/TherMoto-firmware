Import('env')
import os
from pathlib import Path

def before_build(source, target, env):
    print("\n" + "=" * 60)
    print("PATCHING eez-flow.cpp BEFORE BUILD")
    print("=" * 60)
    
    project_dir = Path(env.get("PROJECT_DIR"))
    flow_cpp = project_dir / "lib" / "ui" / "eez-flow.cpp"
    
    if not flow_cpp.exists():
        print(f"File not found: {flow_cpp}")
        return
    
    content = flow_cpp.read_text(encoding='utf-8')
    
    # Замены
    content = content.replace(
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, LV_PART_MAIN)'
    )
    content = content.replace(
        '(int32_t)lv_obj_get_style_opa(obj, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, LV_PART_MAIN)'
    )
    
    flow_cpp.write_text(content, encoding='utf-8')
    print("✓ Patching complete!")
    print("=" * 60 + "\n")

# Запускаем до компиляции
env.Execute(lambda *args, **kwargs: before_build(None, None, env))