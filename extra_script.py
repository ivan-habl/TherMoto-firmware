Import('env')
from pathlib import Path
import hashlib

# ============================================================================
# ПАТЧИНГ eez-flow.cpp ДЛЯ LVGL 9.x (С КЭШИРОВАНИЕМ)
# ============================================================================
def patch_eez_flow(env):
    """
    Патчит eez-flow.cpp для совместимости с LVGL 9.x.
    Использует MD5-хэш для определения необходимости патча.
    """
    print("\n" + "=" * 60)
    print("CHECKING eez-flow.cpp")
    print("=" * 60)
    
    project_dir = Path(env.get("PROJECT_DIR"))
    flow_cpp = project_dir / "lib" / "ui" / "eez-flow.cpp"
    patch_marker = project_dir / ".pio" / ".eez-flow-patched"
    
    # Проверяем существование файла
    if not flow_cpp.exists():
        print(f"⚠️  File not found: {flow_cpp}")
        print("=" * 60 + "\n")
        return
    
    # Читаем файл и вычисляем хэш
    content = flow_cpp.read_text(encoding='utf-8')
    content_hash = hashlib.md5(content.encode()).hexdigest()
    
    # Проверяем, был ли файл уже пропатчен
    if patch_marker.exists():
        cached_hash = patch_marker.read_text().strip()
        if cached_hash == content_hash:
            print("✓ Already patched, skipping")
            print("=" * 60 + "\n")
            return
    
    # Проверяем, нужен ли патч по содержимому
    old_patterns = [
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, 0)'
    ]
    
    needs_patching = any(pattern in content for pattern in old_patterns)
    
    if not needs_patching:
        print("✓ File already has correct LVGL 9.x syntax")
        # Сохраняем маркер, чтобы не проверять снова
        patch_marker.parent.mkdir(parents=True, exist_ok=True)
        patch_marker.write_text(content_hash)
        print("=" * 60 + "\n")
        return
    
    # Применяем патч
    print("⚙️  Patching for LVGL 9.x compatibility...")
    
    # Замена старого синтаксиса LVGL 8.x на LVGL 9.x
    patched_content = content.replace(
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, LV_PART_MAIN)'
    ).replace(
        '(int32_t)lv_obj_get_style_opa(obj, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, LV_PART_MAIN)'
    )
    
    # Записываем изменения
    if patched_content != content:
        flow_cpp.write_text(patched_content, encoding='utf-8')
        
        # Сохраняем новый хэш
        new_hash = hashlib.md5(patched_content.encode()).hexdigest()
        patch_marker.parent.mkdir(parents=True, exist_ok=True)
        patch_marker.write_text(new_hash)
        
        print("✓ Patching complete!")
    else:
        print("⚠️  No changes made")
    
    print("=" * 60 + "\n")

# ============================================================================
# ПРИМЕНЯЕМ ПАТЧ
# ============================================================================
patch_eez_flow(env)