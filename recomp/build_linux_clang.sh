#!/bin/sh
# Linux build using the same compiler as the Windows build (zig/clang -O2) to reproduce
# compiler-specific issues locally.
set -e
cd "$(dirname "$0")"
ZCC="python3 -m ziglang cc -target x86_64-linux-gnu"
FLAGS="-std=gnu11 -O2 -g -w -fno-stack-protector -fcf-protection=none -Iruntime -Iout -DPPC_TRACE"
sh tools/gen.sh
mkdir -p out/objclang
for f in out/recomp_*.c; do o=out/objclang/$(basename $f).o; [ -f "$o" ] && [ "$o" -nt "$f" ] && continue; echo "$f"; done | \
  xargs -r -P "$(nproc)" -I{} sh -c "$ZCC $FLAGS -c {} -o out/objclang/\$(basename {}).o || { rm -f out/objclang/\$(basename {}).o; exit 1; }"
python3 tools/version_header.py >/dev/null
for f in rt_core rt_bootscreen rt_hw rt_input rt_bind rt_pads rt_ios rt_disc rt_gx rt_gxrender rt_gxthread rt_wiimote rt_threads rt_ax rt_hdtex rt_aspect rt_menu rt_gamesetup rt_lyt smb1_physics rt_retro rt_sfx rt_chars rt_charmdl rt_remotes rt_net rt_det rt_state rt_profiles rt_si rt_discord rt_dvd rt_vi rt_exi rt_audio rt_os rt_osalarm rt_perf rt_sdk_lib rt_sdk_mtx rt_sdk_axfx gm_verify gm_c_list gm_f_list gm_f_base gm_f_manager gm_s_state gm_d_base gm_d_actor gm_d_enemy gm_d_enemy_death gm_d_enemy_carry gm_bg gm_m3d gm_m3d_scene gm_m3d_anm gm_m_mtx gm_m_heap gm_m_allocator gm_m_fader gm_d_cc gm_m_2d gm_m_frustum gm_s_lib gm_c_lib gm_m_color gm_d_cd gm_d_rail gm_d_actorcreate gm_d_wipe gm_d_smallscore gm_d_scene gm_d_next gm_d_lytbase gm_d_wm gm_d_stage gm_d_2d gm_d_res gm_d_lytbuild gm_d_lyttextbox gm_d_message gm_d_selectcursor gm_d_util gm_d_misc gm_nw4r_ut gm_egg gm_nw4r_g3d gm_state_ids gm_prologue gm_d_player_base gm_d_player gm_en_enemies gm_d_player_conv gm_eb_boss gm_os gm_ax gm_py_mng gm_mj2d gm_info gm_save_mng gm_nand gm_py_demo gm_game_display gm_fukidashi gm_wm_se gm_wm_connect gm_wm_csvdata gm_wm_demo_actor gm_wm_enemy gm_sc_stage gm_wm_scene gm_wm_effect gm_wm_lib gm_wm_curve gm_wm_obj_actor gm_wm_path gm_wm_map gm_wm_player gm_yoshi_mdl gm_da_wm_player gm_da_wm_map gm_da_wm_subplayer gm_da_wm_objects gm_char_change gm_coin_course gm_file_select gm_menu_windows gm_menu_mode_model gm_menu_multi gm_menu_result gm_menu_select_stock gm_scenes_a gm_scenes_b gm_profile gm_obj_01 gm_obj_02 gm_en_19 gm_en_18 gm_en_17 gm_en_16 gm_en_15 gm_en_14 gm_en_13 gm_en_12 gm_en_11 gm_da_wm_kinoko gm_da_wm_actors_a gm_en_10 gm_da_wm_actors_b gm_da_wm_actors_c gm_obj_03 gm_obj_04 gm_obj_05 gm_obj_06 gm_obj_07 gm_obj_08 gm_obj_09 gm_obj_10 gm_obj_11 gm_obj_12 gm_obj_13 gm_obj_14 gm_obj_15 gm_obj_16 gm_obj_17 gm_obj_18 gm_en_01 gm_en_02 gm_en_03 gm_en_04 gm_en_05 gm_en_06 gm_en_07 gm_en_08 gm_en_09 gm_boss_01 gm_boss_02 gm_boss_03 gm_boss_04 gm_boss_05 gm_pl_base gm_d_acpy gm_d_bg gm_leftovers gm_d_boot gm_d_layout_1 gm_d_layout_2 gm_d_player_parts gm_d_course_flow gm_d_bg_collision gm_d_yoshi gm_actor_core gm_d_enemy_core gm_en_base_1 gm_ead_lib gm_snd gm_d_sys gm_egg_core gm_nw4r_g3d_core gm_nw4r_lyt_ef gm_nw4r_snd_core gm_nw4r_ut_math gm_d_actors_ice gm_en_base_2 gm_en_base_3 gm_d_enemy_boss_effects gm_d_koopalings gm_d_level_mech rt_selfupdate rt_plat_linux; do $ZCC $FLAGS -c runtime/$f.c -o out/objclang/$f.o; done
BUILD_TMP=${BUILD_TMP:-/tmp/nsmbw_build}; mkdir -p "$BUILD_TMP"
rm -f out/objclang/rt_bt.o   # (removed: WUD is native, rt_wiimote.c)
for f in out/objclang/*.o; do b=$(basename "$f"); case "$b" in recomp_*.c.o) [ -f "out/${b%.o}" ] || rm -f "$f";; esac; done   # (chunks an earlier generation had)
$ZCC out/objclang/*.o -lm -lpthread -ldl -o "$BUILD_TMP/nsmbw_clang"
echo built $BUILD_TMP/nsmbw_clang   "# test build: run from recomp/ as  \$BUILD_TMP/nsmbw_clang . ../extracted"
find . \( -name '.fuse_hidden*' -o -name '*.tmp*' \) -type f -exec rm -f {} + 2>/dev/null || true
