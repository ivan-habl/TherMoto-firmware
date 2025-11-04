Import('env')
from pathlib import Path
import hashlib

# ============================================================================
# Patching eez-flow.cpp for LVGL 9.x (with caching)
# ============================================================================
def patch_eez_flow(env):
    """
    Patch eez-flow.cpp for LVGL 9.x compatibility.
    Uses MD5 hash to determine if patching is needed.
    """
    print("\n" + "=" * 60)
    print("CHECKING eez-flow.cpp")
    print("=" * 60)
    
    project_dir = Path(env.get("PROJECT_DIR"))
    flow_cpp = project_dir / "lib" / "ui" / "eez-flow.cpp"
    patch_marker = project_dir / ".pio" / ".eez-flow-patched"
    
    # Check file existence
    if not flow_cpp.exists():
        print(f"[WARN] File not found: {flow_cpp}")
        print("=" * 60 + "\n")
        return
    
    # Read file and compute hash
    content = flow_cpp.read_text(encoding='utf-8')
    content_hash = hashlib.md5(content.encode()).hexdigest()
    
    # Check if already patched (by cached hash)
    if patch_marker.exists():
        cached_hash = patch_marker.read_text().strip()
        if cached_hash == content_hash:
            print("[OK] Already patched, skipping")
            print("=" * 60 + "\n")
            return
    
    # Check if patch is needed by content
    old_patterns = [
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, 0)'
    ]
    
    needs_patching = any(pattern in content for pattern in old_patterns)
    
    if not needs_patching:
        print("[OK] File already has correct LVGL 9.x syntax")
        # Save marker to skip checks next time
        patch_marker.parent.mkdir(parents=True, exist_ok=True)
        patch_marker.write_text(content_hash)
        print("=" * 60 + "\n")
        return
    
    # Apply patch
    print("[PATCH] Patching for LVGL 9.x compatibility...")
    
    # Replace LVGL 8.x syntax with LVGL 9.x
    patched_content = content.replace(
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, 0)',
        'lv_obj_get_style_opa((lv_obj_t *)a->user_data, LV_PART_MAIN)'
    ).replace(
        '(int32_t)lv_obj_get_style_opa(obj, 0)',
        '(int32_t)lv_obj_get_style_opa(obj, LV_PART_MAIN)'
    )
    
    # Write changes
    if patched_content != content:
        flow_cpp.write_text(patched_content, encoding='utf-8')
        
        # Save new hash
        new_hash = hashlib.md5(patched_content.encode()).hexdigest()
        patch_marker.parent.mkdir(parents=True, exist_ok=True)
        patch_marker.write_text(new_hash)
        
        print("[OK] Patching complete!")
    else:
        print("[WARN] No changes made")
    
    print("=" * 60 + "\n")

# ============================================================================
# APPLY PATCH
# ============================================================================
patch_eez_flow(env)