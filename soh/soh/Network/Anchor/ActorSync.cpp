#include "ActorSync.h"
#include "Anchor.h"
#include "soh/ObjectExtension/ActorListIndex.h"
#include "soh/Enhancements/game-interactor/GameInteractor_Hooks.h"
#include <chrono>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <cstring>
#include <deque>
#include <cmath>
#include <climits>
#include <algorithm>

#include "ImageOffset.h"
#include "soh/ResourceManagerHelpers.h" // C++ header (declares C++ functions), so outside extern "C"

extern "C" {
#include "macros.h"
#include "variables.h"
#include "functions.h"
#include "src/overlays/actors/ovl_Obj_Oshihiki/z_obj_oshihiki.h"
#include "src/overlays/actors/ovl_En_Jj/z_en_jj.h"
#include "src/overlays/actors/ovl_En_Kz/z_en_kz.h"
#include "src/overlays/actors/ovl_En_Ru1/z_en_ru1.h"
#include "src/overlays/actors/ovl_Boss_Goma/z_boss_goma.h"
#include "src/overlays/actors/ovl_Boss_Dodongo/z_boss_dodongo.h"
#include "src/overlays/actors/ovl_Boss_Ganondrof/z_boss_ganondrof.h"
#include "src/overlays/actors/ovl_Boss_Fd/z_boss_fd.h"
#include "src/overlays/actors/ovl_Boss_Fd2/z_boss_fd2.h"
#include "src/overlays/actors/ovl_Boss_Sst/z_boss_sst.h"
#include "src/overlays/actors/ovl_En_fHG/z_en_fhg.h"
#include "src/overlays/actors/ovl_En_Ik/z_en_ik.h"
#include "src/overlays/actors/ovl_En_Test/z_en_test.h"
#include "src/overlays/actors/ovl_En_Zf/z_en_zf.h"
#include "src/overlays/actors/ovl_En_Dh/z_en_dh.h"
#include "src/overlays/actors/ovl_En_Vali/z_en_vali.h"
#include "src/overlays/actors/ovl_En_Wf/z_en_wf.h"
#include "src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.h"
#include "src/overlays/actors/ovl_En_Niw/z_en_niw.h"
#include "src/overlays/actors/ovl_Bg_Dodoago/z_bg_dodoago.h"
#include "src/overlays/actors/ovl_Bg_Ydan_Hasi/z_bg_ydan_hasi.h"
#include "src/overlays/actors/ovl_Bg_Ydan_Maruta/z_bg_ydan_maruta.h"
#include "src/overlays/actors/ovl_Bg_Ddan_Jd/z_bg_ddan_jd.h"
#include "src/overlays/actors/ovl_Bg_Bdan_Objects/z_bg_bdan_objects.h"
#include "src/overlays/actors/ovl_Bg_Mori_Elevator/z_bg_mori_elevator.h"
#include "src/overlays/actors/ovl_Bg_Mori_Hashira4/z_bg_mori_hashira4.h"
#include "src/overlays/actors/ovl_Bg_Mori_Bigst/z_bg_mori_bigst.h"
#include "src/overlays/actors/ovl_Bg_Haka_Ship/z_bg_haka_ship.h"
#include "src/overlays/actors/ovl_Bg_Haka_Sgami/z_bg_haka_sgami.h"
#include "src/overlays/actors/ovl_Bg_Haka_Trap/z_bg_haka_trap.h"
#include "src/overlays/actors/ovl_Bg_Haka_MeganeBG/z_bg_haka_meganebg.h"
#include "src/overlays/actors/ovl_Bg_Jya_1flift/z_bg_jya_1flift.h"
#include "src/overlays/actors/ovl_Bg_Jya_Lift/z_bg_jya_lift.h"
#include "src/overlays/actors/ovl_Bg_Jya_Goroiwa/z_bg_jya_goroiwa.h"
#include "src/overlays/actors/ovl_Bg_Jya_Zurerukabe/z_bg_jya_zurerukabe.h"
#include "src/overlays/actors/ovl_Bg_Gnd_Firemeiro/z_bg_gnd_firemeiro.h"
#include "src/overlays/actors/ovl_Obj_Lift/z_obj_lift.h"
#include "src/overlays/actors/ovl_Obj_Elevator/z_obj_elevator.h"
#include "src/overlays/actors/ovl_Door_Shutter/z_door_shutter.h"
#include "src/overlays/actors/ovl_En_Door/z_en_door.h"
#include "src/overlays/actors/ovl_Bg_Ice_Shelter/z_bg_ice_shelter.h"
#include "src/overlays/actors/ovl_Bg_Haka_Zou/z_bg_haka_zou.h"
#include "src/overlays/actors/ovl_Bg_Jya_Bombiwa/z_bg_jya_bombiwa.h"
#include "src/overlays/actors/ovl_Bg_Jya_Bombchuiwa/z_bg_jya_bombchuiwa.h"
#include "src/overlays/actors/ovl_Bg_Jya_Megami/z_bg_jya_megami.h"
#include "src/overlays/actors/ovl_Bg_Ydan_Sp/z_bg_ydan_sp.h"
#include "src/overlays/actors/ovl_Bg_Ddan_Kd/z_bg_ddan_kd.h"
#include "src/overlays/actors/ovl_Bg_Menkuri_Eye/z_bg_menkuri_eye.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Sima/z_bg_hidan_sima.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Syoku/z_bg_hidan_syoku.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Fslift/z_bg_hidan_fslift.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Fwbig/z_bg_hidan_fwbig.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Rsekizou/z_bg_hidan_rsekizou.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Sekizou/z_bg_hidan_sekizou.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Rock/z_bg_hidan_rock.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Hrock/z_bg_hidan_hrock.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Dalm/z_bg_hidan_dalm.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Hamstep/z_bg_hidan_hamstep.h"
#include "src/overlays/actors/ovl_Bg_Hidan_Kowarerukabe/z_bg_hidan_kowarerukabe.h"
#include "src/overlays/actors/ovl_Bg_Bombwall/z_bg_bombwall.h"
#include "src/overlays/actors/ovl_Bg_Breakwall/z_bg_breakwall.h"
#include "src/overlays/actors/ovl_Bg_Mizu_Bwall/z_bg_mizu_bwall.h"
#include "src/overlays/actors/ovl_En_Ny/z_en_ny.h"
#include "src/overlays/actors/ovl_Obj_Bombiwa/z_obj_bombiwa.h"
#include "src/overlays/actors/ovl_Obj_Hamishi/z_obj_hamishi.h"
#include "src/overlays/actors/ovl_En_Go2/z_en_go2.h"
#include "src/overlays/actors/ovl_En_Bom/z_en_bom.h"
#include "src/overlays/actors/ovl_En_Bombf/z_en_bombf.h"
#include "src/overlays/actors/ovl_Bg_Haka/z_bg_haka.h"
#include "src/overlays/actors/ovl_Obj_Kibako/z_obj_kibako.h"
#include "src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.h"
#include "src/overlays/actors/ovl_Bg_Heavy_Block/z_bg_heavy_block.h"
#include "src/overlays/actors/ovl_Obj_Timeblock/z_obj_timeblock.h"
#include "src/overlays/actors/ovl_En_Kanban/z_en_kanban.h"
#include "src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.h"
#include "src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.h"
#define this self
#include "src/overlays/actors/ovl_En_Fd/z_en_fd.h"
#undef this
#define this self
#include "src/overlays/actors/ovl_En_Fw/z_en_fw.h"
#undef this
#include "src/overlays/actors/ovl_En_Reeba/z_en_reeba.h"
#include "src/overlays/actors/ovl_En_Skb/z_en_skb.h"
#include "src/overlays/actors/ovl_En_Am/z_en_am.h"
#include "src/overlays/actors/ovl_En_Anubice/z_en_anubice.h"
#include "src/overlays/actors/ovl_En_Bb/z_en_bb.h"
#include "src/overlays/actors/ovl_En_Bw/z_en_bw.h"
#include "src/overlays/actors/ovl_En_Karebaba/z_en_karebaba.h"
#include "src/overlays/actors/ovl_En_Poh/z_en_poh.h"
#include "src/overlays/actors/ovl_En_Sb/z_en_sb.h"
#include "src/overlays/actors/ovl_En_Peehat/z_en_peehat.h"
#include "src/overlays/actors/ovl_En_Weiyer/z_en_weiyer.h"
#include "src/overlays/actors/ovl_En_GeldB/z_en_geldb.h"
#include "src/overlays/actors/ovl_En_Firefly/z_en_firefly.h"
#define this enSt // The header names a parameter this
#include "src/overlays/actors/ovl_En_St/z_en_st.h"
#undef this
#include "src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.h"
#include "src/overlays/actors/ovl_En_Tite/z_en_tite.h"
#include "src/overlays/actors/ovl_En_Okuta/z_en_okuta.h"
#include "src/overlays/actors/ovl_En_Rr/z_en_rr.h"
#include "src/overlays/actors/ovl_En_Mb/z_en_mb.h"
#include "src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.h"
#include "src/overlays/actors/ovl_En_Dodojr/z_en_dodojr.h"
#include "src/overlays/actors/ovl_En_Vm/z_en_vm.h"
#include "src/overlays/actors/ovl_En_Crow/z_en_crow.h"
#include "src/overlays/actors/ovl_En_Bili/z_en_bili.h"
#include "src/overlays/actors/ovl_En_Goma/z_en_goma.h"
#include "src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.h"
#include "src/overlays/actors/ovl_En_Rd/z_en_rd.h"
#include "src/overlays/actors/ovl_En_Fz/z_en_fz.h"
#include "src/overlays/actors/ovl_Boss_Va/z_boss_va.h"
#include "src/overlays/actors/ovl_Boss_Mo/z_boss_mo.h"
#include "src/overlays/actors/ovl_Boss_Tw/z_boss_tw.h"
#include "src/overlays/actors/ovl_Boss_Ganon/z_boss_ganon.h"
#include "src/overlays/actors/ovl_Boss_Ganon2/z_boss_ganon2.h"
#include "src/overlays/actors/ovl_En_Hy/z_en_hy.h"
#include "src/overlays/actors/ovl_En_Daiku_Kakariko/z_en_daiku_kakariko.h"
#include "src/overlays/actors/ovl_En_Cs/z_en_cs.h"
#include "src/overlays/actors/ovl_En_Mm/z_en_mm.h"
#include "src/overlays/actors/ovl_En_Dog/z_en_dog.h"
#include "src/overlays/actors/ovl_En_Horse_Normal/z_en_horse_normal.h"
#include "src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.h"
#include "src/overlays/actors/ovl_En_Kusa/z_en_kusa.h"
#include "src/overlays/actors/ovl_En_Ishi/z_en_ishi.h"
#include "src/overlays/actors/ovl_Bg_Ganon_Otyuka/z_bg_ganon_otyuka.h"
void SkelAnime_SetUpdate(SkelAnime* skelAnime);
extern PlayState* gPlayState;
void ObjOshihiki_OnScene(ObjOshihiki* block, PlayState* play);
void ObjOshihiki_OnActor(ObjOshihiki* block, PlayState* play);
void ObjOshihiki_Push(ObjOshihiki* block, PlayState* play);
void ObjOshihiki_SetupPush(ObjOshihiki* block, PlayState* play);
void ObjOshihiki_SetupFall(ObjOshihiki* block, PlayState* play);
void BossGoma_Defeated(BossGoma* goma, PlayState* play);
void BossGoma_SetupDefeated(BossGoma* goma, PlayState* play);
void BossGoma_FloorAttackPosture(BossGoma* goma, PlayState* play);
void BossGoma_FloorPrepareAttack(BossGoma* goma, PlayState* play);
void BossGoma_FloorAttack(BossGoma* goma, PlayState* play);
void BossGoma_FloorDamaged(BossGoma* goma, PlayState* play);
void BossGoma_FloorLandStruckDown(BossGoma* goma, PlayState* play);
void BossGoma_FloorLand(BossGoma* goma, PlayState* play);
void BossGoma_FloorStunned(BossGoma* goma, PlayState* play);
void BossGoma_FallJump(BossGoma* goma, PlayState* play);
void BossGoma_FallStruckDown(BossGoma* goma, PlayState* play);
void BossGoma_CeilingSpawnGohmas(BossGoma* goma, PlayState* play);
void BossGoma_CeilingPrepareSpawnGohmas(BossGoma* goma, PlayState* play);
void BossGoma_FloorIdle(BossGoma* goma, PlayState* play);
void BossGoma_CeilingIdle(BossGoma* goma, PlayState* play);
void BossGoma_FloorMain(BossGoma* goma, PlayState* play);
void BossGoma_WallClimb(BossGoma* goma, PlayState* play);
void BossGoma_CeilingMoveToCenter(BossGoma* goma, PlayState* play);
void BossDodongo_Walk(BossDodongo* kd, PlayState* play);
void BossDodongo_Inhale(BossDodongo* kd, PlayState* play);
void BossDodongo_BlowFire(BossDodongo* kd, PlayState* play);
void BossDodongo_Roll(BossDodongo* kd, PlayState* play);
void BossDodongo_Explode(BossDodongo* kd, PlayState* play);
void BossDodongo_LayDown(BossDodongo* kd, PlayState* play);
void BossDodongo_Vulnerable(BossDodongo* kd, PlayState* play);
void BossDodongo_GetUp(BossDodongo* kd, PlayState* play);
void BossDodongo_Damaged(BossDodongo* kd, PlayState* play);
void BossDodongo_DeathCutscene(BossDodongo* kd, PlayState* play);
void BossDodongo_SetupDeathCutscene(BossDodongo* kd);
void BossDodongo_SetupExplode(BossDodongo* kd);
void BossGanondrof_Paintings(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Neutral(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Throw(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Block(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Return(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Charge(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Stunned(BossGanondrof* pg, PlayState* play);
void BossGanondrof_Death(BossGanondrof* pg, PlayState* play);
void BossGanondrof_SetupDeath(BossGanondrof* pg, PlayState* play);
void BossFd_Fly(BossFd* fd, PlayState* play);
void BossFd_Wait(BossFd* fd, PlayState* play);
void BossFd2_Emerge(BossFd2* fd2, PlayState* play);
void BossFd2_Idle(BossFd2* fd2, PlayState* play);
void BossFd2_Burrow(BossFd2* fd2, PlayState* play);
void BossFd2_BreatheFire(BossFd2* fd2, PlayState* play);
void BossFd2_ClawSwipe(BossFd2* fd2, PlayState* play);
void BossFd2_Vulnerable(BossFd2* fd2, PlayState* play);
void BossFd2_Damaged(BossFd2* fd2, PlayState* play);
void BossFd2_Death(BossFd2* fd2, PlayState* play);
void BossFd2_Wait(BossFd2* fd2, PlayState* play);
void BossFd2_SetupDeath(BossFd2* fd2, PlayState* play);
void BossSst_HeadNeutral(BossSst* sst, PlayState* play);
void BossSst_HeadWait(BossSst* sst, PlayState* play);
void BossSst_HeadDamagedHand(BossSst* sst, PlayState* play);
void BossSst_HeadReadyCharge(BossSst* sst, PlayState* play);
void BossSst_HeadCharge(BossSst* sst, PlayState* play);
void BossSst_HeadEndCharge(BossSst* sst, PlayState* play);
void BossSst_HeadFrozenHand(BossSst* sst, PlayState* play);
void BossSst_HeadUnfreezeHand(BossSst* sst, PlayState* play);
void BossSst_HeadStunned(BossSst* sst, PlayState* play);
void BossSst_HeadVulnerable(BossSst* sst, PlayState* play);
void BossSst_HeadDamage(BossSst* sst, PlayState* play);
void BossSst_HeadRecover(BossSst* sst, PlayState* play);
void BossSst_HeadDeath(BossSst* sst, PlayState* play);
void BossSst_HeadThrash(BossSst* sst, PlayState* play);
void BossSst_HeadDarken(BossSst* sst, PlayState* play);
void BossSst_HeadFall(BossSst* sst, PlayState* play);
void BossSst_HeadMelt(BossSst* sst, PlayState* play);
void BossSst_HeadFinish(BossSst* sst, PlayState* play);
void BossSst_HandWait(BossSst* sst, PlayState* play);
void BossSst_HandDownbeat(BossSst* sst, PlayState* play);
void BossSst_HandDownbeatEnd(BossSst* sst, PlayState* play);
void BossSst_HandOffbeat(BossSst* sst, PlayState* play);
void BossSst_HandOffbeatEnd(BossSst* sst, PlayState* play);
void BossSst_HandReadySlam(BossSst* sst, PlayState* play);
void BossSst_HandSlam(BossSst* sst, PlayState* play);
void BossSst_HandEndSlam(BossSst* sst, PlayState* play);
void BossSst_HandReadySweep(BossSst* sst, PlayState* play);
void BossSst_HandSweep(BossSst* sst, PlayState* play);
void BossSst_HandReadyPunch(BossSst* sst, PlayState* play);
void BossSst_HandPunch(BossSst* sst, PlayState* play);
void BossSst_HandReadyClap(BossSst* sst, PlayState* play);
void BossSst_HandClap(BossSst* sst, PlayState* play);
void BossSst_HandEndClap(BossSst* sst, PlayState* play);
void BossSst_HandReadyGrab(BossSst* sst, PlayState* play);
void BossSst_HandGrab(BossSst* sst, PlayState* play);
void BossSst_HandCrush(BossSst* sst, PlayState* play);
void BossSst_HandEndCrush(BossSst* sst, PlayState* play);
void BossSst_HandSwing(BossSst* sst, PlayState* play);
void BossSst_HandRetreat(BossSst* sst, PlayState* play);
void BossSst_HandReel(BossSst* sst, PlayState* play);
void BossSst_HandReadyShake(BossSst* sst, PlayState* play);
void BossSst_HandShake(BossSst* sst, PlayState* play);
void BossSst_HandReadyCharge(BossSst* sst, PlayState* play);
void BossSst_HandFrozen(BossSst* sst, PlayState* play);
void BossSst_HandReadyBreakIce(BossSst* sst, PlayState* play);
void BossSst_HandBreakIce(BossSst* sst, PlayState* play);
void BossSst_HandStunned(BossSst* sst, PlayState* play);
void BossSst_HandDamage(BossSst* sst, PlayState* play);
void BossSst_HandRecover(BossSst* sst, PlayState* play);
void BossSst_HandThrash(BossSst* sst, PlayState* play);
void BossSst_HandDarken(BossSst* sst, PlayState* play);
void BossSst_HandFall(BossSst* sst, PlayState* play);
void BossSst_HandMelt(BossSst* sst, PlayState* play);
void BossSst_HandFinish(BossSst* sst, PlayState* play);
void BossSst_HeadSetupDeath(BossSst* head, PlayState* play);
void BossSst_HandSetupDamage(BossSst* hand);
void BossSst_HandReleasePlayer(BossSst* hand, PlayState* play, s32 dropPlayer);
s32* BossSst_GetHandStates(void);
void EnfHG_Approach(EnfHG* horse, PlayState* play);
void EnfHG_Attack(EnfHG* horse, PlayState* play);
void EnfHG_Damage(EnfHG* horse, PlayState* play);
void EnfHG_Retreat(EnfHG* horse, PlayState* play);
void EnfHG_Done(EnfHG* horse, PlayState* play);
void func_80A747C0(EnIk* ik, PlayState* play); // Iron Knuckle: dormant until hit or approached
void func_80A7492C(EnIk* ik, PlayState* play); // Idle
void func_80A74BA4(EnIk* ik, PlayState* play); // Walk
void func_80A74EBC(EnIk* ik, PlayState* play); // Vertical swing
void func_80A7510C(EnIk* ik, PlayState* play); // Pull the axe out of the floor
void func_80A75260(EnIk* ik, PlayState* play); // Horizontal swing
void func_80A7545C(EnIk* ik, PlayState* play); // Recover
void func_80A75530(EnIk* ik, PlayState* play); // Turn-around swing
void func_80A7567C(EnIk* ik, PlayState* play); // Block
void func_80A758B0(EnIk* ik, PlayState* play); // Knocked back
void func_80A75A38(EnIk* ik, PlayState* play); // Death
void func_80A7598C(EnIk* ik);                  // Setup death
void func_80A75FA0(Actor* thisx, PlayState* play); // The fight's update (the Nabooru cutscenes use another)
void EnTest_Idle(EnTest* stalfos, PlayState* play);
void EnTest_WalkAndBlock(EnTest* stalfos, PlayState* play);
void func_80860C24(EnTest* stalfos, PlayState* play); // Walk around Link
void func_80860F84(EnTest* stalfos, PlayState* play); // Sidestep
void EnTest_SlashDown(EnTest* stalfos, PlayState* play);
void EnTest_SlashDownEnd(EnTest* stalfos, PlayState* play);
void EnTest_SlashUp(EnTest* stalfos, PlayState* play);
void EnTest_JumpBack(EnTest* stalfos, PlayState* play);
void EnTest_Jumpslash(EnTest* stalfos, PlayState* play);
void EnTest_JumpUp(EnTest* stalfos, PlayState* play);
void EnTest_StopAndBlock(EnTest* stalfos, PlayState* play);
void EnTest_IdleFromBlock(EnTest* stalfos, PlayState* play);
void func_808621D4(EnTest* stalfos, PlayState* play); // Hit from the front
void func_80862418(EnTest* stalfos, PlayState* play); // Hit from behind
void EnTest_Stunned(EnTest* stalfos, PlayState* play);
void func_808628C8(EnTest* stalfos, PlayState* play); // Sidestep
void func_80862E6C(EnTest* stalfos, PlayState* play); // Collapsed, until it gets up again or its partner falls too
void EnTest_Recoil(EnTest* stalfos, PlayState* play);
void func_80863044(EnTest* stalfos, PlayState* play); // Falling over backwards
void func_8086318C(EnTest* stalfos, PlayState* play); // Falling over forwards
void func_808633E8(EnTest* stalfos, PlayState* play); // Breaking apart
void func_80862FA8(EnTest* stalfos, PlayState* play); // Setup falling over
void func_80B4543C(EnZf* zf, PlayState* play); // Idle
void EnZf_ApproachPlayer(EnZf* zf, PlayState* play);
void EnZf_JumpForward(EnZf* zf, PlayState* play);
void func_80B46098(EnZf* zf, PlayState* play); // Strafe
void func_80B462E4(EnZf* zf, PlayState* play);
void func_80B463E4(EnZf* zf, PlayState* play); // Circle
void EnZf_Slash(EnZf* zf, PlayState* play);
void EnZf_RecoilFromBlockedSlash(EnZf* zf, PlayState* play);
void EnZf_JumpBack(EnZf* zf, PlayState* play);
void EnZf_Stunned(EnZf* zf, PlayState* play);
void EnZf_SheatheSword(EnZf* zf, PlayState* play);
void EnZf_HopAndTaunt(EnZf* zf, PlayState* play);
void EnZf_HopAway(EnZf* zf, PlayState* play);
void EnZf_DrawSword(EnZf* zf, PlayState* play);
void EnZf_Damaged(EnZf* zf, PlayState* play);
void EnZf_JumpUp(EnZf* zf, PlayState* play);
void func_80B483E4(EnZf* zf, PlayState* play); // Block
void EnZf_CircleAroundPlayer(EnZf* zf, PlayState* play);
void EnZf_Die(EnZf* zf, PlayState* play);
void EnZf_SetupDie(EnZf* zf);
s16* EnZf_GetPairState(s32 which);
void EnDh_Wait(EnDh* dh, PlayState* play);
void EnDh_Walk(EnDh* dh, PlayState* play);
void EnDh_Retreat(EnDh* dh, PlayState* play);
void EnDh_Attack(EnDh* dh, PlayState* play);
void EnDh_Burrow(EnDh* dh, PlayState* play);
void EnDh_Damage(EnDh* dh, PlayState* play);
void EnDh_Death(EnDh* dh, PlayState* play);
void EnDh_SetupDeath(EnDh* dh);
void EnVali_Lurk(EnVali* bari, PlayState* play);
void EnVali_DropAppear(EnVali* bari, PlayState* play);
void EnVali_FloatIdle(EnVali* bari, PlayState* play);
void EnVali_Attacked(EnVali* bari, PlayState* play);
void EnVali_Retaliate(EnVali* bari, PlayState* play);
void EnVali_MoveArmsDown(EnVali* bari, PlayState* play);
void EnVali_Burnt(EnVali* bari, PlayState* play);
void EnVali_DivideAndDie(EnVali* bari, PlayState* play);
void EnVali_Stunned(EnVali* bari, PlayState* play);
void EnVali_Frozen(EnVali* bari, PlayState* play);
void EnVali_ReturnToLurk(EnVali* bari, PlayState* play);
void EnVali_SetupDivideAndDie(EnVali* bari, PlayState* play);
void EnVali_Draw(Actor* thisx, PlayState* play);
void EnFirefly_Die(EnFirefly* actor, PlayState* play);
void EnFirefly_DisturbDiveAttack(EnFirefly* actor, PlayState* play);
void EnFirefly_DiveAttack(EnFirefly* actor, PlayState* play);
void EnFirefly_Fall(EnFirefly* actor, PlayState* play);
void EnFirefly_FlyAway(EnFirefly* actor, PlayState* play);
void EnFirefly_FlyIdle(EnFirefly* actor, PlayState* play);
void EnFirefly_FrozenFall(EnFirefly* actor, PlayState* play);
void EnFirefly_Rebound(EnFirefly* actor, PlayState* play);
void EnFirefly_Stunned(EnFirefly* actor, PlayState* play);
void EnFirefly_SetupFall(EnFirefly* keese);
void EnSt_BounceAround(EnSt* actor, PlayState* play);
void EnSt_Die(EnSt* actor, PlayState* play);
void EnSt_FinishBouncing(EnSt* actor, PlayState* play);
void EnSt_LandOnGround(EnSt* actor, PlayState* play);
void EnSt_MoveToGround(EnSt* actor, PlayState* play);
void EnSt_ReturnToCeiling(EnSt* actor, PlayState* play);
void EnSt_WaitOnGround(EnSt* actor, PlayState* play);
void EnDekunuts_BeDamaged(EnDekunuts* actor, PlayState* play);
void EnDekunuts_BeStunned(EnDekunuts* actor, PlayState* play);
void EnDekunuts_BeginRun(EnDekunuts* actor, PlayState* play);
void EnDekunuts_Burrow(EnDekunuts* actor, PlayState* play);
void EnDekunuts_Die(EnDekunuts* actor, PlayState* play);
void EnDekunuts_Gasp(EnDekunuts* actor, PlayState* play);
void EnDekunuts_LookAround(EnDekunuts* actor, PlayState* play);
void EnDekunuts_Run(EnDekunuts* actor, PlayState* play);
void EnDekunuts_Stand(EnDekunuts* actor, PlayState* play);
void EnDekunuts_ThrowNut(EnDekunuts* actor, PlayState* play);
void EnDekunuts_SetupDie(EnDekunuts* scrub);
void EnTite_Attack(EnTite* actor, PlayState* play);
void EnTite_DeathCry(EnTite* actor, PlayState* play);
void EnTite_FlipOnBack(EnTite* actor, PlayState* play);
void EnTite_FlipUpright(EnTite* actor, PlayState* play);
void EnTite_Idle(EnTite* actor, PlayState* play);
void EnTite_MoveTowardPlayer(EnTite* actor, PlayState* play);
void EnTite_Recoil(EnTite* actor, PlayState* play);
void EnTite_Stunned(EnTite* actor, PlayState* play);
void EnTite_TurnTowardPlayer(EnTite* actor, PlayState* play);
void EnTite_SetupDeathCry(EnTite* tektite);
void EnOkuta_Appear(EnOkuta* actor, PlayState* play);
void EnOkuta_Die(EnOkuta* actor, PlayState* play);
void EnOkuta_Freeze(EnOkuta* actor, PlayState* play);
void EnOkuta_Hide(EnOkuta* actor, PlayState* play);
void EnOkuta_Shoot(EnOkuta* actor, PlayState* play);
void EnOkuta_WaitToDie(EnOkuta* actor, PlayState* play);
void EnOkuta_WaitToShoot(EnOkuta* actor, PlayState* play);
void EnOkuta_SetupWaitToDie(EnOkuta* octorok);
void EnRr_Approach(EnRr* actor, PlayState* play);
void EnRr_Damage(EnRr* actor, PlayState* play);
void EnRr_Death(EnRr* actor, PlayState* play);
void EnRr_GrabPlayer(EnRr* actor, PlayState* play);
void EnRr_Reach(EnRr* actor, PlayState* play);
void EnRr_Retreat(EnRr* actor, PlayState* play);
void EnRr_Stunned(EnRr* actor, PlayState* play);
void EnRr_SetupDeath(EnRr* likeLike);
void EnMb_ClubAttack(EnMb* actor, PlayState* play);
void EnMb_ClubDamaged(EnMb* actor, PlayState* play);
void EnMb_ClubDamagedWhileKneeling(EnMb* actor, PlayState* play);
void EnMb_ClubDead(EnMb* actor, PlayState* play);
void EnMb_ClubWaitAfterAttack(EnMb* actor, PlayState* play);
void EnMb_ClubWaitPlayerNear(EnMb* actor, PlayState* play);
void EnMb_SpearDamaged(EnMb* actor, PlayState* play);
void EnMb_SpearDead(EnMb* actor, PlayState* play);
void EnMb_SpearEndChargeQuick(EnMb* actor, PlayState* play);
void EnMb_SpearGuardLookAround(EnMb* actor, PlayState* play);
void EnMb_SpearGuardPrepareAndCharge(EnMb* actor, PlayState* play);
void EnMb_SpearGuardWalk(EnMb* actor, PlayState* play);
void EnMb_SpearPatrolEndCharge(EnMb* actor, PlayState* play);
void EnMb_SpearPatrolImmediateCharge(EnMb* actor, PlayState* play);
void EnMb_SpearPatrolPrepareAndCharge(EnMb* actor, PlayState* play);
void EnMb_SpearPatrolTurnTowardsWaypoint(EnMb* actor, PlayState* play);
void EnMb_SpearPatrolWalkTowardsWaypoint(EnMb* actor, PlayState* play);
void EnMb_Stunned(EnMb* actor, PlayState* play);
void EnMb_SetupClubDead(EnMb* moblin);
void EnMb_SetupSpearDead(EnMb* moblin);
void EnDodongo_BreatheFire(EnDodongo* actor, PlayState* play);
void EnDodongo_Death(EnDodongo* actor, PlayState* play);
void EnDodongo_EndBreatheFire(EnDodongo* actor, PlayState* play);
void EnDodongo_Idle(EnDodongo* actor, PlayState* play);
void EnDodongo_Stunned(EnDodongo* actor, PlayState* play);
void EnDodongo_SwallowBomb(EnDodongo* actor, PlayState* play);
void EnDodongo_SweepTail(EnDodongo* actor, PlayState* play);
void EnDodongo_Walk(EnDodongo* actor, PlayState* play);
void EnDodongo_SetupDeath(EnDodongo* dodongo, PlayState* play);
void EnDodojr_CrawlTowardsTarget(EnDodojr* actor, PlayState* play);
void EnDodojr_DeathSequence(EnDodojr* actor, PlayState* play);
void EnDodojr_EatBomb(EnDodojr* actor, PlayState* play);
void EnDodojr_EmergeFromGround(EnDodojr* actor, PlayState* play);
void EnDodojr_JumpAttackBounce(EnDodojr* actor, PlayState* play);
void EnDodojr_StandardDeathBounce(EnDodojr* actor, PlayState* play);
void EnDodojr_Stunned(EnDodojr* actor, PlayState* play);
void EnDodojr_StunnedBounce(EnDodojr* actor, PlayState* play);
void EnDodojr_SwallowBomb(EnDodojr* actor, PlayState* play);
void EnDodojr_SwallowedBombDeathBounce(EnDodojr* actor, PlayState* play);
void EnDodojr_SwallowedBombDeathSequence(EnDodojr* actor, PlayState* play);
void EnDodojr_WaitFreezeFrames(EnDodojr* actor, PlayState* play);
void EnDodojr_SetupStandardDeathBounce(EnDodojr* babyDodongo);
void EnVm_Attack(EnVm* actor, PlayState* play);
void EnVm_Die(EnVm* actor, PlayState* play);
void EnVm_Stun(EnVm* actor, PlayState* play);
void EnVm_Wait(EnVm* actor, PlayState* play);
void EnVm_SetupDie(EnVm* beamos);
void EnCrow_Damaged(EnCrow* actor, PlayState* play);
void EnCrow_Die(EnCrow* actor, PlayState* play);
void EnCrow_DiveAttack(EnCrow* actor, PlayState* play);
void EnCrow_FlyIdle(EnCrow* actor, PlayState* play);
void EnCrow_Respawn(EnCrow* actor, PlayState* play);
void EnCrow_TurnAway(EnCrow* actor, PlayState* play);
void EnCrow_SetupDamaged(EnCrow* guay, PlayState* play);
void EnBili_ApproachPlayer(EnBili* actor, PlayState* play);
void EnBili_Burnt(EnBili* actor, PlayState* play);
void EnBili_Climb(EnBili* actor, PlayState* play);
void EnBili_Die(EnBili* actor, PlayState* play);
void EnBili_DischargeLightning(EnBili* actor, PlayState* play);
void EnBili_FloatIdle(EnBili* actor, PlayState* play);
void EnBili_Frozen(EnBili* actor, PlayState* play);
void EnBili_Recoil(EnBili* actor, PlayState* play);
void EnBili_SetNewHomeHeight(EnBili* actor, PlayState* play);
void EnBili_SpawnedFlyApart(EnBili* actor, PlayState* play);
void EnBili_Stunned(EnBili* actor, PlayState* play);
void EnBili_SetupDie(EnBili* biri);
void EnGoma_ChasePlayer(EnGoma* actor, PlayState* play);
void EnGoma_Dead(EnGoma* actor, PlayState* play);
void EnGoma_Die(EnGoma* actor, PlayState* play);
void EnGoma_EggFallToGround(EnGoma* actor, PlayState* play);
void EnGoma_Flee(EnGoma* actor, PlayState* play);
void EnGoma_Hatch(EnGoma* actor, PlayState* play);
void EnGoma_Hurt(EnGoma* actor, PlayState* play);
void EnGoma_Jump(EnGoma* actor, PlayState* play);
void EnGoma_Land(EnGoma* actor, PlayState* play);
void EnGoma_PrepareJump(EnGoma* actor, PlayState* play);
void EnGoma_Stand(EnGoma* actor, PlayState* play);
void EnGoma_Stunned(EnGoma* actor, PlayState* play);
void EnGoma_SetupDie(EnGoma* larva);
void EnWallmas_Cooldown(EnWallmas* actor, PlayState* play);
void EnWallmas_Die(EnWallmas* actor, PlayState* play);
void EnWallmas_Drop(EnWallmas* actor, PlayState* play);
void EnWallmas_JumpToCeiling(EnWallmas* actor, PlayState* play);
void EnWallmas_Land(EnWallmas* actor, PlayState* play);
void EnWallmas_ReturnToCeiling(EnWallmas* actor, PlayState* play);
void EnWallmas_Stand(EnWallmas* actor, PlayState* play);
void EnWallmas_Stun(EnWallmas* actor, PlayState* play);
void EnWallmas_TakeDamage(EnWallmas* actor, PlayState* play);
void EnWallmas_TakePlayer(EnWallmas* actor, PlayState* play);
void EnWallmas_WaitToDrop(EnWallmas* actor, PlayState* play);
void EnWallmas_Walk(EnWallmas* actor, PlayState* play);
void EnWallmas_SetupDie(EnWallmas* wallmaster, PlayState* play);
void EnReeba_Damaged(EnReeba* actor, PlayState* play);
void EnReeba_Die(EnReeba* actor, PlayState* play);
void EnReeba_Move(EnReeba* actor, PlayState* play);
void EnReeba_MoveBig(EnReeba* actor, PlayState* play);
void EnReeba_Recoiled(EnReeba* actor, PlayState* play);
void EnReeba_SetupDamaged(EnReeba* actor, PlayState* play);
void EnReeba_SetupDie(EnReeba* actor, PlayState* play);
void EnReeba_SetupMoveBig(EnReeba* actor, PlayState* play);
void EnReeba_SetupSink(EnReeba* actor, PlayState* play);
void EnReeba_SetupStunned(EnReeba* actor, PlayState* play);
void EnReeba_SetupSurface(EnReeba* actor, PlayState* play);
void EnReeba_Sink(EnReeba* actor, PlayState* play);
void EnReeba_StunDie(EnReeba* actor, PlayState* play);
void EnReeba_StunRecover(EnReeba* actor, PlayState* play);
void EnReeba_Stunned(EnReeba* actor, PlayState* play);
void EnReeba_Surface(EnReeba* actor, PlayState* play);
void EnSkb_Advance(EnSkb* actor, PlayState* play);
void EnSkb_SetupAttack(EnSkb* actor, PlayState* play);
void func_80AFCE5C(EnSkb* actor, PlayState* play);
void func_80AFCFF0(EnSkb* actor, PlayState* play);
void func_80AFD508(EnSkb* actor, PlayState* play);
void func_80AFD59C(EnSkb* actor, PlayState* play);
void func_80AFD6CC(EnSkb* actor, PlayState* play);
void func_80AFD880(EnSkb* actor, PlayState* play);
void func_80AFD7B4(EnSkb* actor, PlayState* play);
void EnAm_Cooldown(EnAm* actor, PlayState* play);
void EnAm_Lunge(EnAm* actor, PlayState* play);
void EnAm_MoveToHome(EnAm* actor, PlayState* play);
void EnAm_RecoilFromDamage(EnAm* actor, PlayState* play);
void EnAm_Ricochet(EnAm* actor, PlayState* play);
void EnAm_RotateToHome(EnAm* actor, PlayState* play);
void EnAm_RotateToInit(EnAm* actor, PlayState* play);
void EnAm_Stunned(EnAm* actor, PlayState* play);
void EnAm_SetupRecoilFromDamage(EnAm* armos, PlayState* play);
void EnAnubice_Die(EnAnubice* actor, PlayState* play);
void EnAnubice_GoToHome(EnAnubice* actor, PlayState* play);
void EnAnubice_Idle(EnAnubice* actor, PlayState* play);
void EnAnubice_SetupDie(EnAnubice* actor, PlayState* play);
void EnAnubice_SetupShootFireball(EnAnubice* actor, PlayState* play);
void EnAnubice_ShootFireball(EnAnubice* actor, PlayState* play);
void EnBb_Blue(EnBb* actor, PlayState* play);
void EnBb_Damage(EnBb* actor, PlayState* play);
void EnBb_Death(EnBb* actor, PlayState* play);
void EnBb_Down(EnBb* actor, PlayState* play);
void EnBb_Green(EnBb* actor, PlayState* play);
void EnBb_Red(EnBb* actor, PlayState* play);
void EnBb_Stunned(EnBb* actor, PlayState* play);
void EnBb_White(EnBb* actor, PlayState* play);
void EnBb_KillFlameTrail(EnBb* bubble);
void EnBb_SetupDeath(EnBb* bubble, PlayState* play);
void func_809CE884(EnBw* actor, PlayState* play);
void func_809CEA24(EnBw* actor, PlayState* play);
void func_809CF7AC(EnBw* actor, PlayState* play);
void func_809CF984(EnBw* actor, PlayState* play);
void func_809CFC4C(EnBw* actor, PlayState* play);
void func_809CFF98(EnBw* actor, PlayState* play);
void func_809D014C(EnBw* actor, PlayState* play);
void func_809D0268(EnBw* actor, PlayState* play);
void func_809D0424(EnBw* actor, PlayState* play);
void func_809D00F4(EnBw* slug);
void EnKarebaba_Awaken(EnKarebaba* actor, PlayState* play);
void EnKarebaba_Dead(EnKarebaba* actor, PlayState* play);
void EnKarebaba_DeadItemDrop(EnKarebaba* actor, PlayState* play);
void EnKarebaba_Dying(EnKarebaba* actor, PlayState* play);
void EnKarebaba_Retract(EnKarebaba* actor, PlayState* play);
void EnKarebaba_Spin(EnKarebaba* actor, PlayState* play);
void EnKarebaba_Upright(EnKarebaba* actor, PlayState* play);
void EnKarebaba_SetupDying(EnKarebaba* baba);
void EnPoh_Appear(EnPoh* actor, PlayState* play);
void EnPoh_Attack(EnPoh* actor, PlayState* play);
void EnPoh_Death(EnPoh* actor, PlayState* play);
void EnPoh_Disappear(EnPoh* actor, PlayState* play);
void EnPoh_Idle(EnPoh* actor, PlayState* play);
void EnPoh_TalkComposer(EnPoh* actor, PlayState* play);
void EnPoh_TalkRegular(EnPoh* actor, PlayState* play);
void func_80ADEAC4(EnPoh* actor, PlayState* play);
void func_80ADEC9C(EnPoh* actor, PlayState* play);
void func_80ADEECC(EnPoh* actor, PlayState* play);
void func_80ADF15C(EnPoh* actor, PlayState* play);
void func_80ADF574(EnPoh* actor, PlayState* play);
void func_80ADF5E0(EnPoh* actor, PlayState* play);
void func_80ADF894(EnPoh* actor, PlayState* play);
void func_80ADFE28(EnPoh* actor, PlayState* play);
void func_80ADFE80(EnPoh* actor, PlayState* play);
void func_80AE009C(EnPoh* actor, PlayState* play);
void func_80ADE48C(EnPoh* poe);
void EnSb_Bounce(EnSb* actor, PlayState* play);
void EnSb_Cooldown(EnSb* actor, PlayState* play);
void EnSb_Lunge(EnSb* actor, PlayState* play);
void EnSb_Open(EnSb* actor, PlayState* play);
void EnSb_TurnAround(EnSb* actor, PlayState* play);
void EnSb_WaitOpen(EnSb* actor, PlayState* play);
void EnPeehat_Adult_StateDie(EnPeehat* actor, PlayState* play);
void EnPeehat_Flying_StateFly(EnPeehat* actor, PlayState* play);
void EnPeehat_Flying_StateLanding(EnPeehat* actor, PlayState* play);
void EnPeehat_Flying_StateRise(EnPeehat* actor, PlayState* play);
void EnPeehat_Ground_StateHover(EnPeehat* actor, PlayState* play);
void EnPeehat_Ground_StateLanding(EnPeehat* actor, PlayState* play);
void EnPeehat_Ground_StateReturnHome(EnPeehat* actor, PlayState* play);
void EnPeehat_Ground_StateRise(EnPeehat* actor, PlayState* play);
void EnPeehat_Ground_StateSeekPlayer(EnPeehat* actor, PlayState* play);
void EnPeehat_StateAttackRecoil(EnPeehat* actor, PlayState* play);
void EnPeehat_StateBoomerangStunned(EnPeehat* actor, PlayState* play);
void EnPeehat_StateExplode(EnPeehat* actor, PlayState* play);
void EnPeehat_Adult_SetStateDie(EnPeehat* peahat);
void EnWeiyer_Attack(EnWeiyer* actor, PlayState* play);
void EnWeiyer_Dead(EnWeiyer* actor, PlayState* play);
void EnWeiyer_Die(EnWeiyer* actor, PlayState* play);
void EnWeiyer_FreeSwim(EnWeiyer* actor, PlayState* play);
void EnWeiyer_Hurt(EnWeiyer* actor, PlayState* play);
void EnWeiyer_OutOfWater(EnWeiyer* actor, PlayState* play);
void EnWeiyer_StuckOnFloor(EnWeiyer* actor, PlayState* play);
void EnWeiyer_Stunned(EnWeiyer* actor, PlayState* play);
void EnWeiyer_TurnAround(EnWeiyer* actor, PlayState* play);
void EnWeiyer_SetupDie(EnWeiyer* stinger);
void EnGeldB_Advance(EnGeldB* actor, PlayState* play);
void EnGeldB_Block(EnGeldB* actor, PlayState* play);
void EnGeldB_Circle(EnGeldB* actor, PlayState* play);
void EnGeldB_Damaged(EnGeldB* actor, PlayState* play);
void EnGeldB_Defeated(EnGeldB* actor, PlayState* play);
void EnGeldB_Flee(EnGeldB* actor, PlayState* play);
void EnGeldB_Jump(EnGeldB* actor, PlayState* play);
void EnGeldB_Pivot(EnGeldB* actor, PlayState* play);
void EnGeldB_Ready(EnGeldB* actor, PlayState* play);
void EnGeldB_RollBack(EnGeldB* actor, PlayState* play);
void EnGeldB_RollForward(EnGeldB* actor, PlayState* play);
void EnGeldB_Sidestep(EnGeldB* actor, PlayState* play);
void EnGeldB_Slash(EnGeldB* actor, PlayState* play);
void EnGeldB_SpinAttack(EnGeldB* actor, PlayState* play);
void EnGeldB_SpinDodge(EnGeldB* actor, PlayState* play);
void EnGeldB_Stunned(EnGeldB* actor, PlayState* play);
void EnGeldB_SetupDefeated(EnGeldB* gerudo);
void func_809BDB90(EnBigokuta* actor, PlayState* play);
void func_809BDC08(EnBigokuta* actor, PlayState* play);
void func_809BDF34(EnBigokuta* actor, PlayState* play);
void func_809BDFC8(EnBigokuta* actor, PlayState* play);
void func_809BE058(EnBigokuta* actor, PlayState* play);
void func_809BE180(EnBigokuta* actor, PlayState* play);
void func_809BE3E4(EnBigokuta* actor, PlayState* play);
void func_809BE4A4(EnBigokuta* actor, PlayState* play);
void func_809BE518(EnBigokuta* actor, PlayState* play);
void func_809BE26C(EnBigokuta* actor, PlayState* play);
void func_809BD5E0(EnBigokuta* octo);
void func_80ADA4A8(EnPoSisters* actor, PlayState* play);
void func_80ADA530(EnPoSisters* actor, PlayState* play);
void func_80ADA6A0(EnPoSisters* actor, PlayState* play);
void func_80ADA7F0(EnPoSisters* actor, PlayState* play);
void func_80ADA8C0(EnPoSisters* actor, PlayState* play);
void func_80ADA9E8(EnPoSisters* actor, PlayState* play);
void func_80ADAAA4(EnPoSisters* actor, PlayState* play);
void func_80ADAC70(EnPoSisters* actor, PlayState* play);
void func_80ADAD54(EnPoSisters* actor, PlayState* play);
void func_80ADAE6C(EnPoSisters* actor, PlayState* play);
void func_80ADB338(EnPoSisters* actor, PlayState* play);
void func_80ADB4B0(EnPoSisters* actor, PlayState* play);
void func_80ADB51C(EnPoSisters* actor, PlayState* play);
void func_80ADB770(EnPoSisters* actor, PlayState* play);
void func_80ADAFC0(EnPoSisters* actor, PlayState* play);
void func_80ADB17C(EnPoSisters* actor, PlayState* play);
void func_80AD99D4(EnPoSisters* poe, PlayState* play);
void EnPoSisters_Draw(Actor* thisx, PlayState* play);
void EnFd_Reappear(EnFd* actor, PlayState* play);
void EnFd_SpinAndGrow(EnFd* actor, PlayState* play);
void EnFd_JumpToGround(EnFd* actor, PlayState* play);
void EnFd_Land(EnFd* actor, PlayState* play);
void EnFd_SpinAndSpawnFire(EnFd* actor, PlayState* play);
void EnFd_Run(EnFd* actor, PlayState* play);
void EnFd_WaitForCore(EnFd* actor, PlayState* play);
void EnFw_Bounce(EnFw* actor, PlayState* play);
void EnFw_Run(EnFw* actor, PlayState* play);
void EnFw_TurnToParentInitPos(EnFw* actor, PlayState* play);
void EnFw_JumpToParentInitPos(EnFw* actor, PlayState* play);
void EnTorch2_SyncDefeat(Actor* thisx, PlayState* play);
void EnNiw_ResetAction(EnNiw* actor, PlayState* play);
void func_80AB6324(EnNiw* actor, PlayState* play);
void func_80AB63A8(EnNiw* actor, PlayState* play);
void func_80AB6450(EnNiw* actor, PlayState* play);
void func_80AB6570(EnNiw* actor, PlayState* play);
void func_80AB6A38(EnNiw* actor, PlayState* play);
void func_80AB6D08(EnNiw* actor, PlayState* play);
void func_80AB6EB4(EnNiw* actor, PlayState* play);
void func_80AB70F8(EnNiw* actor, PlayState* play);
void func_80AB714C(EnNiw* actor, PlayState* play);
void func_80AB7204(EnNiw* actor, PlayState* play);
void func_80AB7290(EnNiw* actor, PlayState* play);
void func_80AB7328(EnNiw* actor, PlayState* play);
void BgHaka_IdleClosed(BgHaka* grave, PlayState* play);
void BgHaka_IdleLockedClosed(BgHaka* grave, PlayState* play);
void BgHaka_Pull(BgHaka* grave, PlayState* play);
void ObjKibako_AirBreak(ObjKibako* crate, PlayState* play);
void BgHeavyBlock_SpawnPieces(BgHeavyBlock* block, PlayState* play);
void BgHeavyBlock_LiftedUp(BgHeavyBlock* block, PlayState* play);
void BgHeavyBlock_Fly(BgHeavyBlock* block, PlayState* play);
void BgHeavyBlock_Land(BgHeavyBlock* block, PlayState* play);
s32 ObjTimeblock_SyncSong(Actor* thisx, s32 flagOn, s32 altBit);
void EnKanban_SyncCut(Actor* thisx, s32 cutType);
void BgYdanHasi_DecWaterTimer(BgYdanHasi* prop, PlayState* play);
void BgYdanHasi_InitWater(BgYdanHasi* prop, PlayState* play);
void BgYdanHasi_MoveWater(BgYdanHasi* prop, PlayState* play);
void BgYdanHasi_SetupThreeBlocks(BgYdanHasi* prop, PlayState* play);
void BgYdanHasi_UpdateFloatingBlock(BgYdanHasi* prop, PlayState* play);
void BgYdanHasi_UpdateThreeBlocks(BgYdanHasi* prop, PlayState* play);
void BgYdanMaruta_DoNothing(BgYdanMaruta* prop, PlayState* play);
void func_808BEFF4(BgYdanMaruta* prop, PlayState* play);
void func_808BF078(BgYdanMaruta* prop, PlayState* play);
void func_808BF108(BgYdanMaruta* prop, PlayState* play);
void func_808BF1EC(BgYdanMaruta* prop, PlayState* play);
void BgDdanJd_Idle(BgDdanJd* prop, PlayState* play);
void BgDdanJd_Move(BgDdanJd* prop, PlayState* play);
void BgBdanObjects_ElevatorOscillate(BgBdanObjects* prop, PlayState* play);
void BgMoriElevator_MoveAboveGround(BgMoriElevator* prop, PlayState* play);
void BgMoriElevator_MoveIntoGround(BgMoriElevator* prop, PlayState* play);
void BgMoriElevator_SetPosition(BgMoriElevator* prop, PlayState* play);
void BgMoriElevator_WaitAfterInit(BgMoriElevator* prop, PlayState* play);
void func_808A2008(BgMoriElevator* prop, PlayState* play);
void BgMoriHashira4_GateOpen(BgMoriHashira4* prop, PlayState* play);
void BgMoriHashira4_GateWait(BgMoriHashira4* prop, PlayState* play);
void BgMoriHashira4_PillarsRotate(BgMoriHashira4* prop, PlayState* play);
void BgMoriBigst_Fall(BgMoriBigst* prop, PlayState* play);
void BgMoriBigst_Landing(BgMoriBigst* prop, PlayState* play);
void BgMoriBigst_StalfosFight(BgMoriBigst* prop, PlayState* play);
void BgMoriBigst_StalfosPairFight(BgMoriBigst* prop, PlayState* play);
void BgHakaShip_ChildUpdatePosition(BgHakaShip* prop, PlayState* play);
void BgHakaShip_CrashFall(BgHakaShip* prop, PlayState* play);
void BgHakaShip_CrashShake(BgHakaShip* prop, PlayState* play);
void BgHakaShip_CutsceneStationary(BgHakaShip* prop, PlayState* play);
void BgHakaShip_Move(BgHakaShip* prop, PlayState* play);
void BgHakaShip_SetupCrash(BgHakaShip* prop, PlayState* play);
void BgHakaShip_WaitForSong(BgHakaShip* prop, PlayState* play);
void BgHakaSgami_SetupSpin(BgHakaSgami* prop, PlayState* play);
void BgHakaSgami_Spin(BgHakaSgami* prop, PlayState* play);
void BgHakaTrap_FanBlade_Idle(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_FireBarrier_Idle(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_FireBarrier_UpdateLayout(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_Guillotine_Fall(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_Guillotine_Lift(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_SpikedCrusher_Fall(BgHakaTrap* prop, PlayState* play);
void BgHakaTrap_SpikedCrusher_Lift(BgHakaTrap* prop, PlayState* play);
void BgHakaMeganeBG_DoNothing(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_ElevatorPlatform_Drop(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_ElevatorPlatform_Raise(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_Gate_Open(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_Gate_WaitForSwitchFlag(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_HiddenMovingPlatform_Idle(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_HiddenMovingPlatform_Move(BgHakaMeganeBG* prop, PlayState* play);
void BgHakaMeganeBG_RotatingPlatform_Spin(BgHakaMeganeBG* prop, PlayState* play);
void BgJya1flift_DelayMove(BgJya1flift* prop, PlayState* play);
void BgJya1flift_DoNothing(BgJya1flift* prop, PlayState* play);
void BgJya1flift_Move(BgJya1flift* prop, PlayState* play);
void BgJya1flift_WaitForSwitch(BgJya1flift* prop, PlayState* play);
void BgJyaLift_DelayMove(BgJyaLift* prop, PlayState* play);
void BgJyaLift_Move(BgJyaLift* prop, PlayState* play);
void BgJyaGoroiwa_Move(BgJyaGoroiwa* prop, PlayState* play);
void BgJyaGoroiwa_Wait(BgJyaGoroiwa* prop, PlayState* play);
void func_8089B7C4(BgJyaZurerukabe* prop, PlayState* play);
void func_8089B870(BgJyaZurerukabe* prop, PlayState* play);
void BgGndFiremeiro_Rise(BgGndFiremeiro* prop, PlayState* play);
void BgGndFiremeiro_Shake(BgGndFiremeiro* prop, PlayState* play);
void BgGndFiremeiro_Sink(BgGndFiremeiro* prop, PlayState* play);
void ObjLift_Fall(ObjLift* prop, PlayState* play);
void ObjLift_Shake(ObjLift* prop, PlayState* play);
void ObjLift_Wait(ObjLift* prop, PlayState* play);
void func_80B92C80(ObjElevator* prop, PlayState* play);
void func_80B92D44(ObjElevator* prop, PlayState* play);
void DoorShutter_Idle(DoorShutter* door, PlayState* play);
void EnDoor_Idle(EnDoor* door, PlayState* play);
void BgIceShelter_Idle(BgIceShelter* ice, PlayState* play);
void BgIceShelter_SetupMelt(BgIceShelter* ice);
void BgHakaZou_WaitForHit(BgHakaZou* statue, PlayState* play);
void BgJyaBombchuiwa_WaitForExplosion(BgJyaBombchuiwa* rock, PlayState* play);
void BgJyaMegami_DetectLight(BgJyaMegami* face, PlayState* play);
void BgYdanSp_FloorWebIdle(BgYdanSp* web, PlayState* play);
void BgYdanSp_BurnWeb(BgYdanSp* web, PlayState* play);
void BgDdanKd_CheckForExplosions(BgDdanKd* stairs, PlayState* play);
void BgDdanKd_LowerStairs(BgDdanKd* stairs, PlayState* play);
void BgMenkuriEye_SyncShot(Actor* thisx, PlayState* play);
void BgDodoago_WaitExplosives(BgDodoago* skull, PlayState* play);
void BgDodoago_LightOneEye(BgDodoago* skull, PlayState* play);
void BgDodoago_OpenJaw(BgDodoago* skull, PlayState* play);
void EnAm_Sleep(EnAm* armos, PlayState* play);
void EnJj_WaitForFish(EnJj* jabu, PlayState* play);
void EnJj_OpenMouth(EnJj* jabu, PlayState* play);
void EnKz_PreMweepWait(EnKz* king, PlayState* play);
void EnKz_SetupMweep(EnKz* king, PlayState* play);
s32 EnKz_SyncMweep(Actor* thisx, PlayState* play, s32 withCamera);
void EnRu1_UpdateEyes(EnRu1* ruto);
extern s32 gCoopRemoteCutscene;
void Cutscene_CoopStart(PlayState* play, void* segment);
void Cutscene_CoopSwitch(PlayState* play, void* segment);
// Blue warps: each player takes their own
extern CutsceneData gChildWarpInCS[];
extern CutsceneData gChildWarpInToTCS[];
extern CutsceneData gChildWarpOutCS[];
extern CutsceneData gChildWarpOutToTCS[];
extern CutsceneData gAdultWarpInCS[];
extern CutsceneData gAdultWarpInToTCS[];
extern CutsceneData gAdultWarpOutCS[];
extern CutsceneData gAdultWarpOutToTCS[];
void func_8088E518(BgHidanSima* platform, PlayState* play);
void func_8088E5D0(BgHidanSima* platform, PlayState* play);
void func_8088E6D0(BgHidanSima* platform, PlayState* play);
void func_8088E760(BgHidanSima* platform, PlayState* play);
void func_8088E7A8(BgHidanSima* platform, PlayState* play);
void func_8088F4B8(BgHidanSyoku* platform, PlayState* play);
void func_8088F514(BgHidanSyoku* platform, PlayState* play);
void func_8088F5A0(BgHidanSyoku* platform, PlayState* play);
void func_8088F62C(BgHidanSyoku* platform, PlayState* play);
void BgHidanFslift_Idle(BgHidanFslift* lift, PlayState* play);
void BgHidanFslift_Descend(BgHidanFslift* lift, PlayState* play);
void BgHidanFslift_Ascend(BgHidanFslift* lift, PlayState* play);
void BgHidanFwbig_Lower(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_Move(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_Rise(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_WaitForCs(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_WaitForPlayer(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_WaitForSwitch(BgHidanFwbig* wall, PlayState* play);
void BgHidanFwbig_WaitForTimer(BgHidanFwbig* wall, PlayState* play);
void EnNy_Move(EnNy* spike, PlayState* play);
void EnNy_TurnToStone(EnNy* spike, PlayState* play);
void func_80ABD11C(EnNy* spike, PlayState* play);
void func_80ABCE50(EnNy* spike, PlayState* play);
void func_80ABCE90(EnNy* spike, PlayState* play);
void func_80ABCEEC(EnNy* spike, PlayState* play);
void EnNy_SetupDie(EnNy* spike, PlayState* play);
void EnNy_Die(EnNy* spike, PlayState* play);
void EnNy_UpdateDeath(Actor* thisx, PlayState* play);
void EnNy_DrawDeathEffect(Actor* thisx, PlayState* play);
void func_8086ED70(BgBombwall* wall, PlayState* play);
void BgBreakwall_Wait(BgBreakwall* wall, PlayState* play);
void BgMizuBwall_Idle(BgMizuBwall* wall, PlayState* play);
void func_808896B8(BgHidanHrock* pillar, PlayState* play);
void BgHidanKowarerukabe_Break(BgHidanKowarerukabe* wall, PlayState* play);
void BgHidanDalm_Wait(BgHidanDalm* totem, PlayState* play);
void BgHidanDalm_Shrink(BgHidanDalm* totem, PlayState* play);
void func_8088D434(BgHidanSekizou* statue, PlayState* play);
void ObjBombiwa_Break(ObjBombiwa* rock, PlayState* play);
void ObjHamishi_Break(ObjHamishi* rock, PlayState* play);
void EnGo2_GoronRollingBigContinueRolling(EnGo2* goron, PlayState* play);
void EnGo2_ContinueRolling(EnGo2* goron, PlayState* play);
void EnGo2_SlowRolling(EnGo2* goron, PlayState* play);
void EnGo2_GroundRolling(EnGo2* goron, PlayState* play);
void EnGo2_ReverseRolling(EnGo2* goron, PlayState* play);
void EnDekubaba_Grow(EnDekubaba* baba, PlayState* play);
void EnDekubaba_Retract(EnDekubaba* baba, PlayState* play);
void EnDekubaba_DecideLunge(EnDekubaba* baba, PlayState* play);
void EnDekubaba_PrepareLunge(EnDekubaba* baba, PlayState* play);
void EnDekubaba_Lunge(EnDekubaba* baba, PlayState* play);
void EnDekubaba_PullBack(EnDekubaba* baba, PlayState* play);
void EnDekubaba_Recover(EnDekubaba* baba, PlayState* play);
void EnDekubaba_Hit(EnDekubaba* baba, PlayState* play);
void EnDekubaba_StunnedVertical(EnDekubaba* baba, PlayState* play);
void EnDekubaba_Sway(EnDekubaba* baba, PlayState* play);
void EnDekubaba_PrunedSomersault(EnDekubaba* baba, PlayState* play);
void EnDekubaba_ShrinkDie(EnDekubaba* baba, PlayState* play);
void EnDekubaba_SetupShrinkDie(EnDekubaba* baba);
void EnWf_Wait(EnWf* wolfos, PlayState* play);
void EnWf_RunAtPlayer(EnWf* wolfos, PlayState* play);
void EnWf_SearchForPlayer(EnWf* wolfos, PlayState* play);
void EnWf_RunAroundPlayer(EnWf* wolfos, PlayState* play);
void EnWf_Slash(EnWf* wolfos, PlayState* play);
void EnWf_RecoilFromBlockedSlash(EnWf* wolfos, PlayState* play);
void EnWf_BackflipAway(EnWf* wolfos, PlayState* play);
void EnWf_Stunned(EnWf* wolfos, PlayState* play);
void EnWf_Damaged(EnWf* wolfos, PlayState* play);
void EnWf_SomersaultAndAttack(EnWf* wolfos, PlayState* play);
void EnWf_Blocking(EnWf* wolfos, PlayState* play);
void EnWf_Sidestep(EnWf* wolfos, PlayState* play);
void EnWf_Die(EnWf* wolfos, PlayState* play);
void EnWf_SetupDie(EnWf* wolfos);
void EnRd_Idle(EnRd* redead, PlayState* play);
void EnRd_WalkToPlayer(EnRd* redead, PlayState* play);
void EnRd_WalkToHome(EnRd* redead, PlayState* play);
void EnRd_WalkToParent(EnRd* redead, PlayState* play);
void EnRd_Grab(EnRd* redead, PlayState* play);
void EnRd_AttemptPlayerFreeze(EnRd* redead, PlayState* play);
void EnRd_StandUp(EnRd* redead, PlayState* play);
void EnRd_Crouch(EnRd* redead, PlayState* play);
void EnRd_Damaged(EnRd* redead, PlayState* play);
void EnRd_Stunned(EnRd* redead, PlayState* play);
void EnRd_Dead(EnRd* redead, PlayState* play);
void EnRd_SetupDead(EnRd* redead);
void EnFz_Wait(EnFz* freezard, PlayState* play);
void EnFz_Appear(EnFz* freezard, PlayState* play);
void EnFz_AimForMove(EnFz* freezard, PlayState* play);
void EnFz_MoveTowardsPlayer(EnFz* freezard, PlayState* play);
void EnFz_AimForFreeze(EnFz* freezard, PlayState* play);
void EnFz_BlowSmoke(EnFz* freezard, PlayState* play);
void EnFz_Disappear(EnFz* freezard, PlayState* play);
void EnFz_BlowSmokeStationary(EnFz* freezard, PlayState* play);
void EnFz_Melt(EnFz* freezard, PlayState* play);
void EnFz_Despawn(EnFz* freezard, PlayState* play);
void EnFz_SetupDespawn(EnFz* freezard, PlayState* play);
void BossVa_BodyPhase1(BossVa* va, PlayState* play);
void BossVa_BodyPhase2(BossVa* va, PlayState* play);
void BossVa_BodyPhase3(BossVa* va, PlayState* play);
void BossVa_BodyPhase4(BossVa* va, PlayState* play);
void BossVa_BodyDeath(BossVa* va, PlayState* play);
void BossVa_SetupBodyDeath(BossVa* va, PlayState* play);
void BossVa_SupportAttached(BossVa* va, PlayState* play);
void BossVa_SupportCut(BossVa* va, PlayState* play);
void BossVa_SetupSupportCut(BossVa* va, PlayState* play);
void BossVa_BariPhase2Attack(BossVa* va, PlayState* play);
void BossVa_BariPhase3Attack(BossVa* va, PlayState* play);
void BossVa_BariPhase3Stunned(BossVa* va, PlayState* play);
void BossVa_BariDeath(BossVa* va, PlayState* play);
void BossVa_KillBari(BossVa* va, PlayState* play);
void* BossVa_GetSyncStatic(s32 which);
Actor* BossVa_SpawnPart(BossVa* body, PlayState* play, s16 params);
BossMo* BossMo_GetTentacle(s32 which);
void BossTw_FlyTo(BossTw* tw, PlayState* play);
void BossTw_TurnToPlayer(BossTw* tw, PlayState* play);
void BossTw_ShootBeam(BossTw* tw, PlayState* play);
void BossTw_FinishBeamShoot(BossTw* tw, PlayState* play);
void BossTw_HitByBeam(BossTw* tw, PlayState* play);
void BossTw_Laugh(BossTw* tw, PlayState* play);
void BossTw_Spin(BossTw* tw, PlayState* play);
void BossTw_Wait(BossTw* tw, PlayState* play);
void BossTw_MergeCS(BossTw* tw, PlayState* play);
void BossTw_DeathCS(BossTw* tw, PlayState* play);
void BossTw_TwinrovaMergeCS(BossTw* tw, PlayState* play);
void BossTw_TwinrovaFly(BossTw* tw, PlayState* play);
void BossTw_TwinrovaArriveAtTarget(BossTw* tw, PlayState* play);
void BossTw_TwinrovaChargeBlast(BossTw* tw, PlayState* play);
void BossTw_TwinrovaShootBlast(BossTw* tw, PlayState* play);
void BossTw_TwinrovaDoneBlastShoot(BossTw* tw, PlayState* play);
void BossTw_TwinrovaStun(BossTw* tw, PlayState* play);
void BossTw_TwinrovaGetUp(BossTw* tw, PlayState* play);
void BossTw_TwinrovaSpin(BossTw* tw, PlayState* play);
void BossTw_TwinrovaLaugh(BossTw* tw, PlayState* play);
void BossTw_TwinrovaDeathCS(BossTw* tw, PlayState* play);
void BossTw_TwinrovaSetupDeathCS(BossTw* tw, PlayState* play);
void BossTw_SetupShootBeam(BossTw* tw, PlayState* play);
void BossTw_SetupHitByBeam(BossTw* tw, PlayState* play);
BossTw* BossTw_GetSister(s32 which);
u8* BossTw_GetBlastState(s32 which);
void BossGanon_Wait(BossGanon* gdf, PlayState* play);
void BossGanon_ChargeLightBall(BossGanon* gdf, PlayState* play);
void BossGanon_PlayTennis(BossGanon* gdf, PlayState* play);
void BossGanon_SetupWait(BossGanon* gdf, PlayState* play);
void BossGanon_PoundFloor(BossGanon* gdf, PlayState* play);
void BossGanon_ChargeBigMagic(BossGanon* gdf, PlayState* play);
void BossGanon_Block(BossGanon* gdf, PlayState* play);
void BossGanon_HitByLightBall(BossGanon* gdf, PlayState* play);
void BossGanon_Vulnerable(BossGanon* gdf, PlayState* play);
void BossGanon_Damaged(BossGanon* gdf, PlayState* play);
void BossGanon_DeathAndTowerCutscene(BossGanon* gdf, PlayState* play);
void BossGanon_SetupDeathCutscene(BossGanon* gdf, PlayState* play);
void BossGanon_SetupHitByLightBall(BossGanon* gdf, PlayState* play);
void func_808FFDB0(BossGanon2* ganon, PlayState* play); // Back to guarding (waits for its object)
void func_808FFEBC(BossGanon2* ganon, PlayState* play); // Guard
void func_808FFFE0(BossGanon2* ganon, PlayState* play); // Reflected a hit
void func_80900104(BossGanon2* ganon, PlayState* play); // Stunned by a light arrow
void func_8090026C(BossGanon2* ganon, PlayState* play); // Damaged
void func_80900344(BossGanon2* ganon, PlayState* play); // Walk or run
void func_80900650(BossGanon2* ganon, PlayState* play); // Sword swing
void func_80900890(BossGanon2* ganon, PlayState* play); // Downed (local: each player picks up their own sword)
void func_8090120C(BossGanon2* ganon, PlayState* play); // Defeated
void func_80900818(BossGanon2* ganon, PlayState* play); // Setup downed
void func_80901020(BossGanon2* ganon, PlayState* play); // Setup defeated
void func_809000A0(BossGanon2* ganon, PlayState* play); // Setup stunned
void EnHy_Walk(EnHy* hy, PlayState* play);
void EnHy_Pace(EnHy* hy, PlayState* play);
void EnDaikuKakariko_Wait(EnDaikuKakariko* daiku, PlayState* play);
void EnDaikuKakariko_Run(EnDaikuKakariko* daiku, PlayState* play);
void EnDaikuKakariko_StopRunning(EnDaikuKakariko* daiku, PlayState* play);
void EnCs_Walk(EnCs* cs, PlayState* play);
void EnCs_Wait(EnCs* cs, PlayState* play);
void func_80AAE294(EnMm* mm, PlayState* play); // Running Man: run
void func_80AAE224(EnMm* mm, PlayState* play); // Sit down
void func_80AAE50C(EnMm* mm, PlayState* play); // Get up
void func_80AAE598(EnMm* mm, PlayState* play); // Wait
void EnDog_FollowPath(EnDog* dog, PlayState* play);
void EnDog_ChooseMovement(EnDog* dog, PlayState* play);
void EnDog_Wait(EnDog* dog, PlayState* play);
void ObjTsubo_AirBreak(ObjTsubo* pot, PlayState* play);
void EnKusa_SpawnFragments(EnKusa* bush, PlayState* play);
void EnKusa_SetupCut(EnKusa* bush);
void EnIshi_SpawnFragmentsSmall(EnIshi* rock, PlayState* play);
void EnIshi_SpawnFragmentsLarge(EnIshi* rock, PlayState* play);
void BgGanonOtyuka_WaitToFall(BgGanonOtyuka* tile, PlayState* play);
void CollisionCheck_ApplyDamage(PlayState* play, CollisionCheckContext* colChkCtx, Collider* collider,
                                ColliderInfo* info);
}

namespace AnchorActorSync {

static const std::string ACTOR_STATE = "ACTOR_STATE";
static const std::string ACTOR_HEALTH = "ACTOR_HEALTH";
static const std::string ACTOR_KILL = "ACTOR_KILL";
static const std::string ACTOR_SPAWN = "ACTOR_SPAWN";
static const std::string PROP_EVENT = "PROP_EVENT";
static const std::string BOMBS = "BOMBS";
static const std::string BLOCK_PUSH = "BLOCK_PUSH";
static const std::string BLOCK_POS = "BLOCK_POS";
static const std::string BOSS_STATE = "BOSS_STATE";
static const std::string BOSS_HIT = "BOSS_HIT";
static const std::string BOSS_DEFEATED = "BOSS_DEFEATED";
static const std::string PROP_BREAK = "PROP_BREAK";
static const std::string CUTSCENE = "CUTSCENE";
static const std::string RUTO = "RUTO";

namespace {

// All in game frames, 20 per second
constexpr uint32_t STATE_TIMEOUT = 40;        // A room owner's enemy state stays in charge this long
constexpr uint32_t STATE_REFRESH = 10;        // Resend enemies that haven't changed this often
constexpr uint32_t HEALTH_RESEND = 20;        // Remind the room owner about damage it hasn't applied
constexpr uint32_t SLOW_TICK = 40;            // Moved blocks and dead enemies are resent this often
constexpr uint32_t BLOCK_SETTLE_FRAMES = 60;  // Ignore block positions this long after a push
constexpr uint32_t ZERO_HEALTH_GRACE = 30;    // Someone else's enemy at 0 health gets this long to die by itself

// Actor ID, room and spawn list index. The ID makes sure two clients never match different actors (a different scene
// layer, or an actor that only one of them spawned). Sent as a JSON number, so it must stay below 2^53.
typedef uint64_t Key;

struct RemoteEnemy {
    Vec3f pos;
    s16 shapeRotY;
    s16 worldRotY;
    s16 health;
    uint32_t frame;
};

struct SentEnemy {
    Vec3s pos;
    s16 shapeRotY;
    s16 worldRotY;
    s16 health;
    uint32_t frame;
};

struct Block {
    Vec3f spawnPos;
    ObjOshihikiActionFunc prevFunc = nullptr;
    bool remotePush = false; // The push in progress came from another player, so don't send it back
    uint32_t lastPushFrame = 0;
    std::deque<nlohmann::json> pendingPushes; // Pushes that arrived while the block was busy
};

uint32_t sFrame = 0;
std::map<std::string, uint32_t> sStateCounters; // For tests: what became of incoming ACTOR_STATE packets
s16 sScene = -1;
s8 sRoom = -1;
double sRoomSince = 0;    // When this player walked into the room it's in (NowMs)
double sLastFrameAt = 0;  // When this game last ran a frame (NowMs)
uint32_t sPeersFrame = UINT32_MAX;
bool sHasPeers = false;
std::unordered_map<Key, RemoteEnemy> sRemote;
std::unordered_map<Key, SentEnemy> sSent;
std::unordered_map<Key, s16> sLastHealth;
std::unordered_map<Key, uint32_t> sHealthSentFrame;
std::unordered_set<Key> sDead;       // Killed by anyone this visit
std::unordered_set<Key> sKilledHere; // ...of those, the ones this game killed, which play out their own death
// Enemies that someone else took to 0 health, and when. Some deaths aren't defeats (a Freezard melting), so this game
// may never hear more about them.
std::unordered_map<Key, uint32_t> sRemoteZero;
std::unordered_map<Key, Block> sBlocks;
// IDs for actors that aren't in a spawn list but are made by one that is, worked out when they spawn
std::unordered_map<Actor*, Key> sDerivedKeys;
std::unordered_set<Actor*> sSeenActors; // Updated with their key at least once (see CheckNewActor)

bool HasStateSyncDef(Actor* actor);
bool IsSpawnable(s16 actorId);
void OwnSpawn(Actor* actor);

Key MakeKey(s16 actorId, s8 room, s16 index) {
    return ((Key)(u16)actorId << 24) | ((Key)(u8)room << 16) | (u16)index;
}

s8 KeyRoom(Key key) {
    return (s8)(key >> 16);
}

// Only actors from a room's spawn list have an ID every client agrees on
bool GetKey(Actor* actor, Key* key) {
    if (actor->room < 0) {
        return false;
    }
    s16 index = GetActorListIndex(actor);
    if (index < 0) {
        auto derived = sDerivedKeys.find(actor);
        if (derived == sDerivedKeys.end()) {
            return false;
        }
        *key = derived->second;
        return true;
    }
    *key = MakeKey(actor->id, actor->room, index);
    return true;
}

// Actors made during play by one from a spawn list (one each) take their ID from it, with the slot telling apart
// several of the same kind. Worked out on the child's first update: its init runs inside the spawn call, before the
// spawner is set as its parent.
struct DerivedKeyRule {
    s16 childId;
    s16 parentId;
    u8 (*slot)(Actor* child); // 0-63; nullptr for 0
};

const DerivedKeyRule sDerivedKeyRules[] = {
    { ACTOR_OBJ_OSHIHIKI, ACTOR_OBJ_MAKEOSHIHIKI, nullptr }, // Push blocks
    { ACTOR_EN_BIGOKUTA, ACTOR_BG_BDAN_OBJECTS, nullptr },   // Big Octo, from its platform
    { ACTOR_EN_ANUBICE, ACTOR_EN_ANUBICE_TAG, nullptr },     // Anubis, from its trigger
    { ACTOR_EN_POH, ACTOR_BG_HAKA, nullptr },                // The Poe that comes out of a pulled grave
};

void DeriveKey(Actor* actor) {
    if (actor->room < 0 || actor->parent == nullptr || sDerivedKeys.contains(actor) ||
        GetActorListIndex(actor) >= 0) {
        return;
    }
    if ((actor->parent->id == ACTOR_EN_ENCOUNT1 || actor->parent->id == ACTOR_EN_ENCOUNT2) && IsSpawnable(actor->id)) {
        OwnSpawn(actor);
        return;
    }
    for (const DerivedKeyRule& rule : sDerivedKeyRules) {
        if (actor->id != rule.childId || actor->parent->id != rule.parentId) {
            continue;
        }
        s16 parentIndex = GetActorListIndex(actor->parent);
        if (parentIndex >= 0 && parentIndex < 0x100) {
            u8 slot = rule.slot != nullptr ? rule.slot(actor) & 0x3F : 0;
            sDerivedKeys[actor] = MakeKey(actor->id, actor->room, 0x4000 | slot << 8 | parentIndex);
        }
        return;
    }
}

bool IsEnabled() {
    Anchor* anchor = Anchor::Instance;
    return anchor != nullptr && anchor->isConnected && anchor->roomState.syncActors && anchor->IsSaveLoaded();
}

bool IsPeer(const AnchorClient& client) {
    return !client.self && client.online && client.isSaveLoaded && client.actorSync &&
           client.sceneNum == gPlayState->sceneNum && client.sceneLayer == gSaveContext.sceneLayer &&
           client.clientVersion == Anchor::clientVersion;
}

bool HasPeers() {
    if (sPeersFrame != sFrame) {
        sPeersFrame = sFrame;
        sHasPeers = false;
        for (auto& [clientId, client] : Anchor::Instance->clients) {
            if (IsPeer(client)) {
                sHasPeers = true;
                break;
            }
        }
    }
    return sHasPeers;
}

bool IsRoomOccupied(s8 room) {
    if (gPlayState->roomCtx.curRoom.num == room) {
        return true;
    }
    for (auto& [clientId, client] : Anchor::Instance->clients) {
        if (IsPeer(client) && client.curRoomNum == room) {
            return true;
        }
    }
    return false;
}

constexpr uint32_t ROOM_TIME_SLACK = 2000; // Players who walked in this close together (ms) count as arriving at once
constexpr double PEER_STALL_MS = 1500;     // A player whose updates stopped this long ago isn't running the game
constexpr double OWN_STALL_MS = 1000;      // This game stopped this long (hidden, covered, frozen): back as a newcomer

// The player who has been in a room the longest runs its enemies, so someone who walks in (or comes back after
// leaving or reloading) follows the fight that's going on instead of restarting it from their fresh copy. When that
// player leaves, or their game stops running (their updates stop coming), whoever has been there longest after them
// carries on. Time in the room is measured by the clock, not in frames, since players' frame rates differ. Players
// who arrived together (a warp) go by lowest client ID. When nobody is in it, everyone runs their own.
uint32_t RoomOwner(s8 room) {
    Anchor* anchor = Anchor::Instance;
    double now = NowMs();
    std::vector<std::pair<uint32_t, uint32_t>> present; // Client ID, ms in the room
    if (gPlayState->roomCtx.curRoom.num == room) {
        present.emplace_back(anchor->ownClientId, (uint32_t)(now - sRoomSince));
    }
    for (auto& [clientId, client] : anchor->clients) {
        if (IsPeer(client) && client.curRoomNum == room && now - client.lastPlayerUpdateAt < PEER_STALL_MS) {
            present.emplace_back(clientId, client.roomMs);
        }
    }
    uint32_t longest = 0;
    for (auto& [clientId, ms] : present) {
        longest = std::max(longest, ms);
    }
    uint32_t owner = UINT32_MAX;
    for (auto& [clientId, ms] : present) {
        if (ms + ROOM_TIME_SLACK >= longest && clientId < owner) {
            owner = clientId;
        }
    }
    return owner == UINT32_MAX ? anchor->ownClientId : owner;
}

bool OwnsRoom(s8 room) {
    return RoomOwner(room) == Anchor::Instance->ownClientId;
}

void SendToPeers(nlohmann::json& payload) {
    payload["sceneNum"] = gPlayState->sceneNum;
    payload["quiet"] = true;
    for (auto& [clientId, client] : Anchor::Instance->clients) {
        if (IsPeer(client)) {
            payload["targetClientId"] = clientId;
            Anchor::Instance->SendJsonToRemote(payload);
        }
    }
}

bool IsForThisScene(nlohmann::json& payload) {
    return IsEnabled() && payload.value("sceneNum", (s16)SCENE_ID_MAX) == gPlayState->sceneNum;
}

Actor* FindActor(Key key) {
    for (int category = 0; category < ACTORCAT_MAX; category++) {
        for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr; actor = actor->next) {
            Key actorKey;
            if (actor->room == KeyRoom(key) && GetKey(actor, &actorKey) && actorKey == key) {
                return actor;
            }
        }
    }
    return nullptr;
}

// MARK: - Spawned enemies

// Enemies a spawner makes during play (Stalchildren, Leevers, Tektites and Wolfos in the fields) aren't in any spawn
// list. Each game's spawners still run around its own Link; whoever spawned one runs it, and everyone else gets a copy.
// Their keys stay under 2^53 so they survive the relay server's JSON.
constexpr Key SPAWNED_BIT = 1ull << 52;
std::unordered_map<Key, uint32_t> sSpawnOwner;
uint16_t sSpawnSeq = 0;

bool IsSpawnedKey(Key key) {
    return (key & SPAWNED_BIT) != 0;
}

// Who runs it: whoever spawned it, or for everything else the room owner
uint32_t KeyOwner(Key key) {
    if (IsSpawnedKey(key)) {
        auto it = sSpawnOwner.find(key);
        return it != sSpawnOwner.end() ? it->second : Anchor::Instance->ownClientId;
    }
    return RoomOwner(KeyRoom(key));
}

bool OwnsKey(Key key) {
    return KeyOwner(key) == Anchor::Instance->ownClientId;
}

bool OwnsActor(Actor* actor, Key key) {
    return IsSpawnedKey(key) ? OwnsKey(key) : OwnsRoom(actor->room);
}

bool IsSpawnable(s16 actorId) {
    switch (actorId) {
        case ACTOR_EN_SKB:
        case ACTOR_EN_REEBA:
        case ACTOR_EN_TITE:
        case ACTOR_EN_WF:
        case ACTOR_EN_FIRE_ROCK: // Death Mountain's falling rocks
            return true;
        default:
            return false;
    }
}

void SendSpawn(Actor* actor, Key key) {
    nlohmann::json payload;
    payload["type"] = ACTOR_SPAWN;
    payload["key"] = key;
    payload["id"] = actor->id;
    payload["params"] = actor->params;
    payload["room"] = actor->room;
    payload["pos"] = { actor->world.pos.x, actor->world.pos.y, actor->world.pos.z };
    payload["rot"] = { actor->world.rot.x, actor->world.rot.y, actor->world.rot.z };
    SendToPeers(payload);
}

// One this game's spawner just made
void OwnSpawn(Actor* actor) {
    uint32_t self = Anchor::Instance->ownClientId;
    Key key = SPAWNED_BIT | ((Key)(self & 0xFFF) << 40) | MakeKey(actor->id, actor->room, sSpawnSeq++ & 0x7FFF);
    sDerivedKeys[actor] = key;
    sSpawnOwner[key] = self;
    if (HasPeers()) {
        SendSpawn(actor, key);
    }
}

// Now and then, for anyone who came in later
void ResendSpawns() {
    uint32_t self = Anchor::Instance->ownClientId;
    for (auto& [actor, key] : sDerivedKeys) {
        if (IsSpawnedKey(key) && KeyOwner(key) == self && actor->update != nullptr && !sDead.contains(key)) {
            SendSpawn(actor, key);
        }
    }
}

// Copies whose spawner left the scene or the game go with them
void DropOrphanSpawns() {
    uint32_t self = Anchor::Instance->ownClientId;
    for (auto& [actor, key] : sDerivedKeys) {
        if (!IsSpawnedKey(key) || actor->update == nullptr) {
            continue;
        }
        uint32_t owner = KeyOwner(key);
        if (owner == self) {
            continue;
        }
        auto client = Anchor::Instance->clients.find(owner);
        if (client == Anchor::Instance->clients.end() || !IsPeer(client->second)) {
            Actor_Kill(actor);
        }
    }
}

// The one that spawned it is gone without being defeated (wandered off, burrowed away)
void OnSpawnedDestroy(Actor* actor) {
    auto derived = sDerivedKeys.find(actor);
    if (derived == sDerivedKeys.end() || !IsSpawnedKey(derived->second)) {
        return;
    }
    Key key = derived->second;
    if (OwnsKey(key) && IsEnabled() && !sDead.contains(key) && HasPeers()) {
        nlohmann::json payload;
        payload["type"] = ACTOR_KILL;
        payload["actors"] = nlohmann::json::array({ key });
        payload["effect"] = false;
        SendToPeers(payload);
    }
    sSpawnOwner.erase(key);
}

void CheckScene() {
    if (gPlayState->sceneNum != sScene) {
        Reset();
        sScene = gPlayState->sceneNum;
    }
}

// MARK: - Enemies

// Things that are enemies only some of the time, or that only spawn or time others
bool IsSyncedEnemy(Actor* actor) {
    if (actor->category != ACTORCAT_ENEMY || HasStateSyncDef(actor)) {
        return false;
    }
    switch (actor->id) {
        case ACTOR_EN_ZL3:
        case ACTOR_EN_DAIKU:
        case ACTOR_EN_ELF:
        case ACTOR_EN_DNT_NOMAL:
        case ACTOR_EN_SHOPNUTS:
        case ACTOR_EN_BOM:
        case ACTOR_EN_BOMBF:
        case ACTOR_EN_ATTACK_NIW:
        case ACTOR_EN_DHA: // Dead Hand's hands: each game's grab its own Link
        case ACTOR_EN_ENCOUNT1:
        case ACTOR_EN_ENCOUNT2:
        case ACTOR_OBJ_ROOMTIMER:
            return false;
        case ACTOR_EN_AM: // An Armos statue that's pushed around (pushing syncs on its own)
            return actor->params != ARMOS_STATUE;
        default:
            return true;
    }
}

// Enemies go after whichever Link is closest, not just the local one
void TargetNearestLink(Actor* actor) {
    Player* player = GET_PLAYER(gPlayState);
    Actor* nearest = &player->actor;
    f32 nearestDistSq = Math3D_Vec3fDistSq(&actor->world.pos, &player->actor.world.pos);

    for (Actor* npc = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; npc != nullptr; npc = npc->next) {
        if (npc->update != DummyPlayer_Update) {
            continue;
        }
        auto client = Anchor::Instance->clients.find(Anchor::Instance->GetDummyPlayerClientId(npc));
        if (client == Anchor::Instance->clients.end() || !client->second.online || !client->second.isSaveLoaded ||
            client->second.sceneNum != gPlayState->sceneNum) {
            continue;
        }
        f32 distSq = Math3D_Vec3fDistSq(&actor->world.pos, &npc->world.pos);
        if (distSq < nearestDistSq) {
            nearestDistSq = distSq;
            nearest = npc;
        }
    }

    if (nearest != &player->actor) {
        actor->xzDistToPlayer = Actor_WorldDistXZToActor(actor, nearest);
        actor->yDistToPlayer = Actor_HeightDiff(actor, nearest);
        actor->xyzDistToPlayerSq = SQ(actor->xzDistToPlayer) + SQ(actor->yDistToPlayer);
        actor->yawTowardsPlayer = Actor_WorldYawTowardActor(actor, nearest);
    }
}

// Pull a locally run enemy to where the room owner has it
void FollowRoomOwner(Actor* actor, Key key) {
    auto it = sRemote.find(key);
    if (it == sRemote.end() || sFrame - it->second.frame > STATE_TIMEOUT) {
        return;
    }
    RemoteEnemy& remote = it->second;

    if (Math3D_Vec3fDistSq(&actor->world.pos, &remote.pos) > SQ(150.0f)) {
        actor->world.pos = remote.pos;
    } else {
        actor->world.pos.x += (remote.pos.x - actor->world.pos.x) * 0.5f;
        actor->world.pos.y += (remote.pos.y - actor->world.pos.y) * 0.5f;
        actor->world.pos.z += (remote.pos.z - actor->world.pos.z) * 0.5f;
    }
    actor->shape.rot.y = remote.shapeRotY;
    actor->world.rot.y = remote.worldRotY;

    if (remote.health < actor->colChkInfo.health) {
        actor->colChkInfo.health = MAX(remote.health, 0);
        sLastHealth[key] = actor->colChkInfo.health;
        if (actor->colChkInfo.health == 0) {
            sRemoteZero.emplace(key, sFrame);
        }
    }
}

// The game doesn't update an enemy outside the camera's view, so one the room owner has flying at this player would
// stay frozen (and unseen) wherever it was last in view here. Move those along too, so they come into view where the
// room owner has them.
void FollowRoomOwnerOffscreen() {
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_ENEMY].head; actor != nullptr; actor = actor->next) {
        Key key;
        if (actor->update == nullptr ||
            (actor->flags & (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_INSIDE_CULLING_VOLUME)) ||
            !IsSyncedEnemy(actor) || !GetKey(actor, &key) || sDead.contains(key) || OwnsActor(actor, key)) {
            continue;
        }
        FollowRoomOwner(actor, key);
    }
}

// The game only updates an actor near its own camera. Enemies this game runs for everyone (as room owner, or because
// it spawned them) also have to keep going near another player's Link, or they'd freeze where that player is fighting
// them. Marked after the frame's drawing, which works out what's in view, and before the next frame's updates.
void KeepActorsNearPeersAwakeHere() {
    if (gPlayState == nullptr || !IsEnabled() || !HasPeers()) {
        return;
    }
    std::vector<Vec3f> links;
    for (Actor* npc = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; npc != nullptr; npc = npc->next) {
        if (npc->update != DummyPlayer_Update) {
            continue;
        }
        auto client = Anchor::Instance->clients.find(Anchor::Instance->GetDummyPlayerClientId(npc));
        if (client != Anchor::Instance->clients.end() && IsPeer(client->second)) {
            links.push_back(npc->world.pos);
        }
    }
    if (links.empty()) {
        return;
    }
    constexpr f32 AWAKE_DIST_SQ = 1500.0f * 1500.0f;
    for (s32 category = 0; category < ACTORCAT_MAX; category++) {
        if (category == ACTORCAT_PLAYER) {
            continue;
        }
        for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr; actor = actor->next) {
            Key key;
            if (actor->update == nullptr || (actor->flags & ACTOR_FLAG_INSIDE_CULLING_VOLUME) ||
                (!IsSyncedEnemy(actor) && !HasStateSyncDef(actor)) || !GetKey(actor, &key) || !OwnsActor(actor, key)) {
                continue;
            }
            for (Vec3f link : links) {
                if (Math3D_Vec3fDistSq(&actor->world.pos, &link) < AWAKE_DIST_SQ) {
                    actor->flags |= ACTOR_FLAG_INSIDE_CULLING_VOLUME;
                    break;
                }
            }
        }
    }
}

void KillEnemy(Actor* actor, bool withEffect) {
    if (withEffect) {
        static Vec3f zero = { 0.0f, 0.0f, 0.0f };
        Vec3f pos = actor->world.pos;
        pos.y += 20.0f;
        EffectSsDeadDb_Spawn(gPlayState, &pos, &zero, &zero, 150, 0, 255, 255, 255, 255, 0, 0, 255, 1, 9, true);
        SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 40, NA_SE_EN_EXTINCT);
    }
    Actor_Kill(actor);
}

void SendHealth(Key key, s16 health) {
    sHealthSentFrame[key] = sFrame;
    nlohmann::json payload;
    payload["type"] = ACTOR_HEALTH;
    payload["key"] = key;
    payload["health"] = health;
    SendToPeers(payload);
}

void EnemyPreUpdate(Actor* actor, Key key, bool* should) {
    if (sDead.contains(key) && !sKilledHere.contains(key)) {
        // Someone else already killed it this visit
        Actor_Kill(actor);
        *should = false;
        return;
    }
    // Someone else took it to 0 health, so its own death never started here
    auto zero = sRemoteZero.find(key);
    if (zero != sRemoteZero.end() && actor->colChkInfo.health == 0 && sFrame - zero->second > ZERO_HEALTH_GRACE) {
        sDead.insert(key);
        KillEnemy(actor, true);
        *should = false;
        return;
    }
    TargetNearestLink(actor);
    if (!OwnsActor(actor, key)) {
        FollowRoomOwner(actor, key);
    }
}

void EnemyPostUpdate(Actor* actor, Key key) {
    if (actor->update == nullptr) {
        return;
    }
    bool ownsRoom = OwnsActor(actor, key);
    if (!ownsRoom) {
        FollowRoomOwner(actor, key);
    }

    // Damage dealt here goes to everyone else
    s16 health = actor->colChkInfo.health;
    auto last = sLastHealth.find(key);
    if (last == sLastHealth.end()) {
        sLastHealth[key] = health;
    } else if (health < last->second) {
        last->second = health;
        SendHealth(key, health);
    } else {
        last->second = health;
    }

    // Keep reminding the room owner of damage it hasn't applied yet (lost packet, or it just took over the room)
    if (!ownsRoom) {
        auto remote = sRemote.find(key);
        if (remote != sRemote.end() && sFrame - remote->second.frame <= STATE_TIMEOUT &&
            remote->second.health > health && sFrame - sHealthSentFrame[key] >= HEALTH_RESEND) {
            SendHealth(key, health);
        }
    }
}

void SendEnemyStates() {
    nlohmann::json list = nlohmann::json::array();
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_ENEMY].head; actor != nullptr; actor = actor->next) {
        Key key;
        if (actor->update == nullptr || !IsSyncedEnemy(actor) || !GetKey(actor, &key) || sDead.contains(key) ||
            !OwnsActor(actor, key)) {
            continue;
        }

        SentEnemy now = { { (s16)lroundf(actor->world.pos.x), (s16)lroundf(actor->world.pos.y),
                            (s16)lroundf(actor->world.pos.z) },
                          actor->shape.rot.y,
                          actor->world.rot.y,
                          actor->colChkInfo.health,
                          sFrame };
        auto sent = sSent.find(key);
        if (sent != sSent.end() && sFrame - sent->second.frame < STATE_REFRESH &&
            sent->second.pos.x == now.pos.x && sent->second.pos.y == now.pos.y && sent->second.pos.z == now.pos.z &&
            sent->second.shapeRotY == now.shapeRotY && sent->second.worldRotY == now.worldRotY &&
            sent->second.health == now.health) {
            continue;
        }
        sSent[key] = now;
        list.push_back({ key, now.pos.x, now.pos.y, now.pos.z, now.shapeRotY, now.worldRotY,
                         now.health });
    }

    if (!list.empty()) {
        nlohmann::json payload;
        payload["type"] = ACTOR_STATE;
        payload["actors"] = list;
        SendToPeers(payload);
    }
}

void SendDeadList() {
    if (sDead.empty()) {
        return;
    }
    nlohmann::json list = nlohmann::json::array();
    for (Key key : sDead) {
        list.push_back(key);
    }
    nlohmann::json payload;
    payload["type"] = ACTOR_KILL;
    payload["actors"] = list;
    payload["effect"] = false;
    SendToPeers(payload);
}

// Enemies respawn when their room loads again, like in single player, once nobody is left in it
void ForgetDeadInEmptyRooms() {
    std::erase_if(sDead, [](Key key) { return !IsRoomOccupied(KeyRoom(key)); });
    std::erase_if(sKilledHere, [](Key key) { return !IsRoomOccupied(KeyRoom(key)); });
    std::erase_if(sRemoteZero, [](const auto& entry) { return !IsRoomOccupied(KeyRoom(entry.first)); });
}

// MARK: - Push blocks

bool IsBlockIdle(ObjOshihiki* block) {
    return block->actionFunc == ObjOshihiki_OnScene || block->actionFunc == ObjOshihiki_OnActor;
}

Block& TrackBlock(Actor* actor, Key key) {
    auto it = sBlocks.find(key);
    if (it == sBlocks.end()) {
        it = sBlocks.emplace(key, Block()).first;
        it->second.spawnPos = actor->world.pos;
        it->second.prevFunc = ((ObjOshihiki*)actor)->actionFunc;
    }
    return it->second;
}

// Start the same push the other player made, from where they started it
void ApplyBlockPush(ObjOshihiki* block, Block& tracked, nlohmann::json& payload) {
    Actor* actor = &block->dyna.actor;
    auto from = payload["from"];
    actor->home.pos = { from[0].get<f32>(), from[1].get<f32>(), from[2].get<f32>() };
    actor->world.pos = actor->home.pos;
    f32 direction = payload["direction"].get<f32>();
    s16 angle = payload["angle"].get<s16>();
    block->dyna.unk_150 = direction;
    block->dyna.unk_158 = angle;
    actor->world.rot.y = angle;
    block->yawSin = Math_SinS(angle);
    block->yawCos = Math_CosS(angle);
    block->direction = direction;
    block->pushDist = 0.0f;
    block->pushSpeed = 0.0f;
    block->timer = 0;
    ObjOshihiki_SetupPush(block, gPlayState);
    tracked.remotePush = true;
    tracked.lastPushFrame = sFrame;
}

void BlockPreUpdate(Actor* actor, Key key) {
    ObjOshihiki* block = (ObjOshihiki*)actor;
    Block& tracked = TrackBlock(actor, key);
    if (!tracked.pendingPushes.empty() && IsBlockIdle(block)) {
        ApplyBlockPush(block, tracked, tracked.pendingPushes.front());
        tracked.pendingPushes.pop_front();
    }
}

void BlockPostUpdate(Actor* actor, Key key) {
    ObjOshihiki* block = (ObjOshihiki*)actor;
    Block& tracked = TrackBlock(actor, key);

    if (block->actionFunc == ObjOshihiki_Push && tracked.prevFunc != ObjOshihiki_Push) {
        tracked.lastPushFrame = sFrame;
        if (!tracked.remotePush) {
            // The local player started pushing it. Nothing has moved yet, so home is still the start position.
            nlohmann::json payload;
            payload["type"] = BLOCK_PUSH;
            payload["key"] = key;
            payload["from"] = { actor->home.pos.x, actor->home.pos.y, actor->home.pos.z };
            payload["direction"] = block->direction;
            payload["angle"] = block->dyna.unk_158;
            SendToPeers(payload);
        }
    }
    if (block->actionFunc != ObjOshihiki_Push) {
        tracked.remotePush = false;
    }
    tracked.prevFunc = block->actionFunc;
}

void SendBlockPositions() {
    nlohmann::json list = nlohmann::json::array();
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_PROP].head; actor != nullptr; actor = actor->next) {
        Key key;
        if (actor->id != ACTOR_OBJ_OSHIHIKI || actor->update == nullptr || !GetKey(actor, &key)) {
            continue;
        }
        auto tracked = sBlocks.find(key);
        if (tracked == sBlocks.end() || !IsBlockIdle((ObjOshihiki*)actor) ||
            Math3D_Vec3fDistSq(&actor->world.pos, &tracked->second.spawnPos) <= 1.0f) {
            continue;
        }
        list.push_back({ key, actor->world.pos.x, actor->world.pos.y, actor->world.pos.z });
    }
    if (!list.empty()) {
        nlohmann::json payload;
        payload["type"] = BLOCK_POS;
        payload["blocks"] = list;
        SendToPeers(payload);
    }
}

// MARK: - Pots, bushes and rocks

/**
 * One player breaking a pot, cutting a bush or picking either (or a rock) up takes it away on everyone's game, with
 * its effect but without its drop, which is the breaker's. Like a dead enemy it stays gone while anyone is in its
 * room. A bush that grows back is only cut, so it grows back on everyone's game. The floor tiles in Ganondorf's
 * room fall on everyone's game when they fall on one (his pound, a light ball or a bomb), instead of each game
 * dropping its own.
 */
std::unordered_map<Actor*, Key> sBreakableKeys;    // From before the frame's update: picking one up takes it out of
std::unordered_map<Actor*, bool> sBreakableWasCut; // its room, which its key needs
std::unordered_set<Key> sGone;                     // Broken or taken by anyone this visit
std::unordered_set<Actor*> sTakenHere;             // ...the ones this game's Link is carrying or threw

bool IsBreakable(Actor* actor) {
    return actor->id == ACTOR_OBJ_TSUBO || actor->id == ACTOR_EN_KUSA || actor->id == ACTOR_EN_ISHI ||
           actor->id == ACTOR_BG_GANON_OTYUKA || actor->id == ACTOR_OBJ_KIBAKO || actor->id == ACTOR_OBJ_KIBAKO2 ||
           actor->id == ACTOR_BG_HEAVY_BLOCK || actor->id == ACTOR_OBJ_BOMBIWA || actor->id == ACTOR_OBJ_HAMISHI;
}

// A golden gauntlet block a Link has picked up (it stays that game's own, and goes from everyone else's)
bool IsLiftedBlock(Actor* actor) {
    if (actor->id != ACTOR_BG_HEAVY_BLOCK) {
        return false;
    }
    BgHeavyBlockActionFunc action = ((BgHeavyBlock*)actor)->actionFunc;
    return action == BgHeavyBlock_LiftedUp || action == BgHeavyBlock_Fly || action == BgHeavyBlock_Land;
}

// Cut (a bush that grows back) or falling (a floor tile): broken, but still there for a while
bool IsCut(Actor* actor) {
    return (actor->id == ACTOR_EN_KUSA && (actor->flags & ACTOR_FLAG_GRASS_DESTROYED)) ||
           (actor->id == ACTOR_BG_GANON_OTYUKA && ((BgGanonOtyuka*)actor)->isFalling);
}

void SendBreak(Key key, bool cut, bool effect) {
    nlohmann::json payload;
    payload["type"] = PROP_BREAK;
    payload["props"] = nlohmann::json::array({ key });
    payload["cut"] = cut;
    payload["effect"] = effect;
    SendToPeers(payload);
}

// What breaking it does on the breaker's game, less the drop
void BreakHere(Actor* actor, bool cut, bool effect) {
    if (actor->id == ACTOR_OBJ_KIBAKO2 && effect) {
        // A big crate breaks by its own code, with what's inside it (sometimes a Gold Skulltula)
        actor->home.rot.z = 1;
        return;
    }
    if (effect) {
        switch (actor->id) {
            case ACTOR_OBJ_TSUBO:
                ObjTsubo_AirBreak((ObjTsubo*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 20, NA_SE_EV_POT_BROKEN);
                break;
            case ACTOR_EN_KUSA:
                EnKusa_SpawnFragments((EnKusa*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 20, NA_SE_EV_PLANT_BROKEN);
                break;
            case ACTOR_OBJ_KIBAKO:
                ObjKibako_AirBreak((ObjKibako*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 20, NA_SE_EV_WOODBOX_BREAK);
                break;
            case ACTOR_OBJ_BOMBIWA:
                ObjBombiwa_Break((ObjBombiwa*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 80, NA_SE_EV_WALL_BROKEN);
                break;
            case ACTOR_OBJ_HAMISHI:
                ObjHamishi_Break((ObjHamishi*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 40, NA_SE_EV_WALL_BROKEN);
                break;
            case ACTOR_BG_HEAVY_BLOCK:
                BgHeavyBlock_SpawnPieces((BgHeavyBlock*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 30, NA_SE_EV_STONE_BOUND);
                break;
            case ACTOR_EN_ISHI:
                if ((actor->params & 1) == ROCK_LARGE) {
                    EnIshi_SpawnFragmentsLarge((EnIshi*)actor, gPlayState);
                } else {
                    EnIshi_SpawnFragmentsSmall((EnIshi*)actor, gPlayState);
                }
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 20, NA_SE_EV_ROCK_BROKEN);
                break;
        }
    }
    if (actor->id == ACTOR_BG_GANON_OTYUKA) {
        // Its own code makes it fall (with the flash that warns of it) once it's told to
        BgGanonOtyuka* tile = (BgGanonOtyuka*)actor;
        if (cut && tile->actionFunc == BgGanonOtyuka_WaitToFall) {
            tile->isFalling = true;
        }
    } else if (cut) {
        // A bush that grows back: cut, the way its own code cuts it
        EnKusa_SetupCut((EnKusa*)actor);
        actor->flags |= ACTOR_FLAG_GRASS_DESTROYED;
    } else {
        Actor_Kill(actor);
    }
}

void BreakablePreUpdate(Actor* actor, Key key, bool* should) {
    if (sGone.contains(key) && !sTakenHere.contains(actor)) {
        // Someone else broke or took it this visit
        Actor_Kill(actor);
        *should = false;
        return;
    }
    sBreakableKeys[actor] = key;
    // As it was after its last update: something else can break it in between (Ganondorf drops floor tiles)
    sBreakableWasCut.emplace(actor, IsCut(actor));
}

void BreakablePostUpdate(Actor* actor) {
    auto it = sBreakableKeys.find(actor);
    if (it == sBreakableKeys.end()) {
        return;
    }
    Key key = it->second;
    bool gone = actor->update == nullptr || actor->room == -1 || IsLiftedBlock(actor); // Broken, or picked up
    if (gone && actor->id == ACTOR_BG_GANON_OTYUKA) {
        // A floor tile that has fallen, which it does on everyone's game
        sBreakableKeys.erase(it);
    } else if (gone) {
        sBreakableKeys.erase(it);
        if (actor->update != nullptr) {
            sTakenHere.insert(actor);
        }
        if (sGone.insert(key).second) {
            SendBreak(key, false, true);
        }
    } else if (IsCut(actor) && !sBreakableWasCut[actor]) {
        SendBreak(key, true, true);
    }
    sBreakableWasCut[actor] = IsCut(actor);
}

// They come back when their room loads again, once nobody is left in it
void ForgetGoneInEmptyRooms() {
    std::erase_if(sGone, [](Key key) { return !IsRoomOccupied(KeyRoom(key)); });
}

void SendGoneList() {
    if (sGone.empty()) {
        return;
    }
    nlohmann::json list = nlohmann::json::array();
    for (Key key : sGone) {
        list.push_back(key);
    }
    nlohmann::json payload;
    payload["type"] = PROP_BREAK;
    payload["props"] = list;
    payload["cut"] = false;
    payload["effect"] = false;
    SendToPeers(payload);
}

// MARK: - State-synced actors

/**
 * Bosses and mini-bosses run a state machine that following a position can't keep in step, so the room owner sends
 * the actual state instead: action, timers, animation and transform. Everyone runs the fight from that state, so hits
 * land the same way for everyone; a hit that changes the state on another player's game (a stun, damage) is sent back
 * to the room owner, who carries on from it. Intros and deaths use a camera that belongs to each player's own game, so
 * those play locally: only the fight is shared, and a defeat starts everyone's own death (with its cutscene, blue warp
 * and heart container, or its drop and switch flag).
 *
 * Each state is applied once, when it arrives, between two game frames; the actor runs by itself until the next one.
 * Hits are found by comparing each actor with a copy taken before the frame's updates, so a hit that another actor
 * deals (a reflected projectile, part of the same boss) counts as well as one from the actor's own collision check.
 *
 * This relies on both players running the same build, which Anchor already requires. Action functions are sent as an
 * index into the def's list and animations by their resource path: on desktop each copy of the game is loaded at its own
 * address, so a pointer from someone else's game means nothing here.
 */
typedef void (*ActionFunc)(void*, PlayState*);

// Bytes copied as they are, so never a pointer (or anything holding one)
struct SyncField {
    u16 offset;
    u16 size;
    u8 mask; // Copies only these bits of a byte of flags (0: the whole field)
};

#define ACTION(func) ((ActionFunc)(func))
#define FIELD(type, member) SyncField{ offsetof(type, member), sizeof(((type*)nullptr)->member), 0 }
// From one member to the end of another, for a run of plain numbers
#define FIELDS(type, first, last) \
    SyncField{ offsetof(type, first), offsetof(type, last) + sizeof(((type*)nullptr)->last) - offsetof(type, first), 0 }
#define FLAGS(type, member, bits) SyncField{ offsetof(type, member), 1, (u8)(bits) }

// A file static of the actor's overlay that the fight shares, through an accessor the overlay exports
struct SyncStatic {
    void* (*get)();
    u16 size;
    bool onlyUp = false; // A count that only goes up (one byte): never set back to a lower value
};

constexpr size_t NO_ACTION = SIZE_MAX;

struct HealthSpec {
    u16 offset = offsetof(Actor, colChkInfo.health);
    u8 size = 1; // 1: u8, 2: s16
};

struct StateSyncDef;

struct GroupMember {
    const StateSyncDef* def;
    Actor* (*find)(Actor* leader); // nullptr while it isn't there
    // Parts that come and go during the fight: made when the room owner has one this game doesn't (a transition the
    // room owner's state skipped here), and taken away when the room owner's is gone but this game's still fights
    void (*spawn)(Actor* leader) = nullptr;
    void (*remove)(Actor* member, Actor* leader) = nullptr;
};

struct StateSyncDef {
    const char* name;
    s16 actorId;
    size_t size;                                  // sizeof its struct
    bool (*match)(Actor* actor) = nullptr;        // Which actors with this ID (parts can share it); all if not set
    size_t actionOffset = NO_ACTION;
    std::vector<ActionFunc> fightActions = {};    // Sent as an index into this list
    std::vector<ActionFunc> hitReactions = {};    // Actions a hit puts it in
    std::vector<ActionFunc> localActions = {};    // Fight actions each game plays out by itself (grabbing its own Link)
    bool (*isLocal)(Actor* actor) = nullptr;      // The same, for actors that don't keep their state in an action
    // Starts a local action here when the room owner starts one (a beam each game aims at its own Link); without
    // it, the room owner's local actions are just skipped
    void (*enterLocal)(Actor* actor) = nullptr;
    std::vector<ActionFunc> deathActions = {};
    bool (*isFighting)(Actor* actor) = nullptr;   // Default: in one of the fight actions
    bool (*isDefeated)(Actor* actor) = nullptr;   // Default: in one of the death actions
    bool (*wasHit)(Actor* actor, const void* before) = nullptr; // Hits that change neither the action nor health
    std::vector<size_t> skelAnimes = {};
    HealthSpec health = {};
    bool healthFollowsOwner = false; // Health can go back up (otherwise the lowest anyone has wins)
    std::vector<SyncField> fields = {};
    std::vector<SyncStatic> statics = {};
    void (*onApply)(Actor* actor, const void* before) = nullptr; // After taking someone else's state (start effects)
    bool (*defeat)(Actor* actor) = nullptr; // Starts the death on a game that didn't land the blow (false: not yet)
    std::vector<GroupMember> members = {};        // Other actors in the same fight, sent along with this one
    bool isMember = false;                        // Only synced as part of another actor's group
    bool targetsOwnLink = false;                  // Skip TargetNearestLink
    nlohmann::json (*debug)(Actor* actor) = nullptr; // For tests: more about its state
    // A townsperson, animal and the like: left alone while this game's Link talks to it, holds it or is in a
    // cutscene (they're all this game's own), goes after nobody else's Link, and is sent less often
    bool npc = false;
    u8 sendEvery = 1; // Frames between states the room owner sends
    void (*beforeSnapshot)(Actor* actor) = nullptr; // Room owner: before its state goes out (to note what it's doing)
};

// Each actor as its def describes it, plus a copy of its struct from before the frame's updates
struct Synced {
    const StateSyncDef* def = nullptr;
    std::vector<Actor*> actors;          // The leader, then its members (nullptr when not there)
    std::vector<std::vector<u8>> before; // Each as it was at the last check
    uint32_t sentSeq = 0;                // The last state this game sent as the room owner
    uint32_t seq = 0;                    // The last one it took from the room owner...
    uint32_t seqFrom = 0;                // ...and who that was
    uint32_t hitSeq = 0;                 // The last hit this game sent
    uint32_t holdUntil = 0;              // Until then, the room owner's states are ignored unless they include that hit
    std::unordered_map<uint32_t, uint32_t> hitsTaken; // Room owner: the last hit from each player it has taken
    bool defeated = false;               // Seen or heard about, so it's sent once
    bool pendingDefeat = false;          // Defeated elsewhere while this game was still in the intro
    uint32_t applied = 0;                // For tests: member states applied, and why the last one wasn't
    const char* skipped = "";
    std::unordered_map<std::string, uint32_t> dropped; // For tests: room owner states not applied, by reason
    uint32_t updates = 0;                              // For tests: frames the leader was updated
};

constexpr uint32_t SYNC_HIT_HOLD = 40;
constexpr uint32_t SYNC_SEQ_RESTART = 60;

std::unordered_map<Key, Synced> sSynced;

const std::vector<const StateSyncDef*>& StateSyncDefs();

const StateSyncDef* FindDef(Actor* actor) {
    static std::unordered_map<s16, std::vector<const StateSyncDef*>> byId;
    if (byId.empty()) {
        for (const StateSyncDef* def : StateSyncDefs()) {
            byId[def->actorId].push_back(def);
        }
    }
    auto it = byId.find(actor->id);
    if (it == byId.end()) {
        return nullptr;
    }
    for (const StateSyncDef* def : it->second) {
        if (def->match == nullptr || def->match(actor)) {
            return def;
        }
    }
    return nullptr;
}

bool HasStateSyncDef(Actor* actor) {
    return FindDef(actor) != nullptr;
}

ActionFunc ActionOf(Actor* actor, const StateSyncDef& def) {
    return def.actionOffset == NO_ACTION ? nullptr : *(ActionFunc*)((u8*)actor + def.actionOffset);
}

bool IsIn(const std::vector<ActionFunc>& list, ActionFunc action) {
    return std::find(list.begin(), list.end(), action) != list.end();
}

int ActionIndex(Actor* actor, const StateSyncDef& def) {
    if (def.actionOffset == NO_ACTION) {
        return 0;
    }
    auto it = std::find(def.fightActions.begin(), def.fightActions.end(), ActionOf(actor, def));
    return it == def.fightActions.end() ? -1 : (int)(it - def.fightActions.begin());
}

Actor* sDebugBusy = nullptr; // For tests: as if this game's Link were talking to it

// This game's Link is talking to it, holding it or in a cutscene with it (or any cutscene)
bool IsBusyHere(Actor* actor) {
    Player* player = GET_PLAYER(gPlayState);
    return actor == sDebugBusy || (player->talkActor == actor && (player->stateFlags1 & PLAYER_STATE1_TALKING)) ||
           player->heldActor == actor || actor->parent == &player->actor || player->csActor == actor ||
           Player_InCsMode(gPlayState);
}

bool IsFighting(Actor* actor, const StateSyncDef& def) {
    if (def.npc && IsBusyHere(actor)) {
        return false;
    }
    return def.isFighting != nullptr ? def.isFighting(actor) : ActionIndex(actor, def) >= 0;
}

bool IsDefeated(Actor* actor, const StateSyncDef& def) {
    return def.isDefeated != nullptr ? def.isDefeated(actor) : IsIn(def.deathActions, ActionOf(actor, def));
}

s32 ReadHealthAt(const u8* at, const StateSyncDef& def) {
    return def.health.size == 2 ? *(const s16*)at : *at;
}

s32 ReadHealth(const void* base, const StateSyncDef& def) {
    return ReadHealthAt((const u8*)base + def.health.offset, def);
}

void WriteHealth(void* base, const StateSyncDef& def, s32 health) {
    u8* at = (u8*)base + def.health.offset;
    if (def.health.size == 2) {
        *(s16*)at = (s16)health;
    } else {
        *at = (u8)CLAMP(health, 0, 255);
    }
}

// The animation itself is sent as its pointer, which is the same in every game
constexpr u16 NO_ANIM = 0xFFFF;

struct SkelState {
    u16 animIndex; // Into the snapshot's list of animation paths (NO_ANIM: not a resource path)
    u8 mode;
    f32 startFrame, endFrame, animLength, curFrame, playSpeed;
};

struct ActorBase {
    Vec3f pos;
    Vec3s rot, shapeRot;
    Vec3f velocity;
    f32 speedXZ, gravity;
};

size_t SnapshotSize(const StateSyncDef& def) {
    size_t size = sizeof(ActorBase) + def.health.size + def.skelAnimes.size() * sizeof(SkelState);
    for (const SyncField& field : def.fields) {
        size += field.size;
    }
    for (const SyncStatic& field : def.statics) {
        size += field.size;
    }
    return size;
}

// Animations go by their resource path (__OTR__objects/...), which is the same in every game. This game's own pointer
// for a path is used where it has one, as actors compare skelAnime.animation with their own animations.
std::unordered_map<std::string, void*> sOwnAnims;
std::unordered_set<std::string> sReceivedAnims;   // Paths this game hadn't used yet; nodes keep their address
std::unordered_set<const void*> sReceivedAnimPtrs; // ...and the c_str() pointers handed out for them

bool IsAnimPath(const void* animation) {
    return animation != nullptr && ResourceMgr_OTRSigCheck((char*)animation);
}

void NoteOwnAnim(void* animation) {
    if (IsAnimPath(animation) && !sReceivedAnimPtrs.contains(animation)) {
        sOwnAnims.try_emplace((const char*)animation, animation);
    }
}

// The pointer this game uses for a path someone else sent, or nullptr if it isn't an animation here
void* ResolveAnim(const std::string& path) {
    auto own = sOwnAnims.find(path);
    if (own != sOwnAnims.end()) {
        return own->second;
    }
    auto received = sReceivedAnims.find(path);
    if (received != sReceivedAnims.end()) {
        return (void*)received->c_str();
    }
    if (!path.starts_with("__OTR__") || path.size() > 256 || ResourceMgr_LoadAnimByName(path.c_str()) == nullptr) {
        return nullptr;
    }
    received = sReceivedAnims.insert(path).first;
    sReceivedAnimPtrs.insert(received->c_str());
    return (void*)received->c_str();
}

std::vector<u8> Snapshot(Actor* actor, const StateSyncDef& def, nlohmann::json& anims) {
    anims = nlohmann::json::array();
    std::vector<u8> out;
    out.reserve(SnapshotSize(def));
    auto put = [&](const void* data, size_t size) { out.insert(out.end(), (const u8*)data, (const u8*)data + size); };

    ActorBase base = { actor->world.pos, actor->world.rot, actor->shape.rot, actor->velocity, actor->speedXZ,
                       actor->gravity };
    put(&base, sizeof(base));
    put((u8*)actor + def.health.offset, def.health.size);
    for (const SyncField& field : def.fields) {
        put((u8*)actor + field.offset, field.size);
    }
    for (size_t offset : def.skelAnimes) {
        SkelAnime* skel = (SkelAnime*)((u8*)actor + offset);
        u16 animIndex = NO_ANIM;
        if (IsAnimPath(skel->animation)) {
            NoteOwnAnim(skel->animation);
            animIndex = (u16)anims.size();
            anims.push_back((const char*)skel->animation);
        }
        SkelState state = { animIndex,        skel->mode,       skel->startFrame, skel->endFrame,
                            skel->animLength, skel->curFrame,   skel->playSpeed };
        put(&state, sizeof(state));
    }
    for (const SyncStatic& field : def.statics) {
        put(field.get(), field.size);
    }
    return out;
}

void ApplySnapshot(Actor* actor, const StateSyncDef& def, int action, const std::vector<u8>& data,
                   const nlohmann::json& anims) {
    const u8* in = data.data();
    auto get = [&](void* out, size_t size) {
        memcpy(out, in, size);
        in += size;
    };
    if (def.actionOffset != NO_ACTION) {
        *(ActionFunc*)((u8*)actor + def.actionOffset) = def.fightActions[action];
    }

    ActorBase base;
    get(&base, sizeof(base));
    actor->world.pos = base.pos;
    actor->world.rot = base.rot;
    actor->shape.rot = base.shapeRot;
    actor->velocity = base.velocity;
    actor->speedXZ = base.speedXZ;
    actor->gravity = base.gravity;

    u8 health[2];
    get(health, def.health.size);
    s32 remoteHealth = ReadHealthAt(health, def);
    if (def.healthFollowsOwner || remoteHealth < ReadHealth(actor, def)) {
        WriteHealth(actor, def, remoteHealth);
    }

    for (const SyncField& field : def.fields) {
        u8* at = (u8*)actor + field.offset;
        if (field.mask != 0) {
            *at = (*at & ~field.mask) | (*in & field.mask);
            in++;
        } else {
            get(at, field.size);
        }
    }

    for (size_t offset : def.skelAnimes) {
        SkelAnime* skel = (SkelAnime*)((u8*)actor + offset);
        SkelState state;
        get(&state, sizeof(state));
        NoteOwnAnim(skel->animation);
        void* animation = nullptr;
        if (state.animIndex < anims.size() && anims[state.animIndex].is_string()) {
            animation = ResolveAnim(anims[state.animIndex].get<std::string>());
        }
        // A different animation blends in from the current pose, like a local animation change would
        if (animation != nullptr) {
            bool sameAnim = animation == skel->animation ||
                            (IsAnimPath(skel->animation) && strcmp((char*)animation, (char*)skel->animation) == 0);
            if (!sameAnim || state.mode != skel->mode) {
                skel->animation = animation;
                skel->mode = state.mode;
                SkelAnime_SetUpdate(skel);
            } else {
                skel->animation = animation; // Prefer this game's own pointer for it
            }
        }
        skel->startFrame = state.startFrame;
        skel->endFrame = state.endFrame;
        skel->animLength = state.animLength;
        skel->curFrame = state.curFrame;
        skel->playSpeed = state.playSpeed;
    }

    for (const SyncStatic& field : def.statics) {
        u8* at = (u8*)field.get();
        if (field.onlyUp) {
            *at = MAX(*at, *in);
            in += field.size;
        } else {
            get(at, field.size);
        }
    }
}

// What a def's statics hold right now, to put back after calling the overlay's own code for a transition the room
// owner's state skipped here (which changes them as well)
std::vector<u8> SaveStatics(const StateSyncDef& def) {
    std::vector<u8> out;
    for (const SyncStatic& field : def.statics) {
        out.insert(out.end(), (u8*)field.get(), (u8*)field.get() + field.size);
    }
    return out;
}

void RestoreStatics(const StateSyncDef& def, const std::vector<u8>& saved) {
    const u8* in = saved.data();
    for (const SyncStatic& field : def.statics) {
        memcpy(field.get(), in, field.size);
        in += field.size;
    }
}

std::string Base64(const std::vector<u8>& data) {
    static const char* digits = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((data.size() + 2) / 3 * 4);
    for (size_t i = 0; i < data.size(); i += 3) {
        u32 n = data[i] << 16 | (i + 1 < data.size() ? data[i + 1] << 8 : 0) | (i + 2 < data.size() ? data[i + 2] : 0);
        out += digits[n >> 18 & 63];
        out += digits[n >> 12 & 63];
        out += i + 1 < data.size() ? digits[n >> 6 & 63] : '=';
        out += i + 2 < data.size() ? digits[n & 63] : '=';
    }
    return out;
}

std::vector<u8> Unbase64(const std::string& text) {
    std::vector<u8> out;
    u32 n = 0;
    int bits = 0;
    for (char c : text) {
        int digit = c >= 'A' && c <= 'Z'   ? c - 'A'
                    : c >= 'a' && c <= 'z' ? c - 'a' + 26
                    : c >= '0' && c <= '9' ? c - '0' + 52
                    : c == '+'             ? 62
                    : c == '/'             ? 63
                                           : -1;
        if (digit < 0) {
            break;
        }
        n = n << 6 | digit;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(n >> bits & 0xFF);
        }
    }
    return out;
}

const StateSyncDef& MemberDef(const Synced& synced, size_t i) {
    return i == 0 ? *synced.def : *synced.def->members[i - 1].def;
}

// The leader's actor is found by its key, the members through the leader
void FindMembers(Synced& synced, Actor* leader) {
    synced.actors.resize(synced.def->members.size() + 1);
    synced.before.resize(synced.actors.size());
    synced.actors[0] = leader;
    for (size_t i = 1; i < synced.actors.size(); i++) {
        Actor* member = synced.def->members[i - 1].find(leader);
        if (member != synced.actors[i]) {
            synced.before[i].clear();
        }
        synced.actors[i] = member;
    }
}

Actor* Leader(const Synced& synced) {
    return synced.actors.empty() || synced.actors[0] == nullptr || synced.actors[0]->update == nullptr
               ? nullptr
               : synced.actors[0];
}

void Remember(Synced& synced) {
    for (size_t i = 0; i < synced.actors.size(); i++) {
        Actor* actor = synced.actors[i];
        if (actor != nullptr) {
            synced.before[i].assign((u8*)actor, (u8*)actor + MemberDef(synced, i).size);
        } else {
            synced.before[i].clear();
        }
    }
}

nlohmann::json GroupSnapshot(Synced& synced) {
    nlohmann::json members = nlohmann::json::array();
    for (size_t i = 0; i < synced.actors.size(); i++) {
        Actor* actor = synced.actors[i];
        const StateSyncDef& def = MemberDef(synced, i);
        if (actor == nullptr || actor->update == nullptr || ActionIndex(actor, def) < 0 || !IsFighting(actor, def)) {
            members.push_back(nullptr);
        } else {
            if (def.beforeSnapshot != nullptr) {
                def.beforeSnapshot(actor);
            }
            nlohmann::json anims;
            std::vector<u8> data = Snapshot(actor, def, anims);
            members.push_back({ ActionIndex(actor, def), Base64(data), anims });
        }
    }
    return members;
}

void ApplyGroupSnapshot(Synced& synced, const nlohmann::json& members) {
    if (!members.is_array() || members.size() != synced.actors.size()) {
        synced.skipped = "member count";
        return;
    }
    for (size_t i = 0; i < synced.actors.size(); i++) {
        Actor* actor = synced.actors[i];
        const StateSyncDef& def = MemberDef(synced, i);
        bool alive = actor != nullptr && actor->update != nullptr;
        if (i > 0 && Leader(synced) != nullptr) {
            const GroupMember& member = synced.def->members[i - 1];
            // (Found again first: a packet that came in the same frame may have made it already)
            if (!alive && members[i].is_array() && member.spawn != nullptr && member.find(synced.actors[0]) == nullptr) {
                member.spawn(synced.actors[0]);
            } else if (alive && members[i].is_null() && member.remove != nullptr && IsFighting(actor, def)) {
                member.remove(actor, synced.actors[0]);
                continue;
            }
        }
        if (!alive || !members[i].is_array()) {
            synced.skipped = actor == nullptr ? "no actor" : "no state";
            continue;
        }
        if (members[i].size() < 3 || !members[i][0].is_number_integer() || !members[i][1].is_string() ||
            !members[i][2].is_array() || members[i][2].size() > def.skelAnimes.size()) {
            synced.skipped = "bad state";
            continue;
        }
        int action = members[i][0].get<int>();
        std::vector<u8> data = Unbase64(members[i][1].get<std::string>());
        const nlohmann::json& anims = members[i][2];
        if (data.size() != SnapshotSize(def) ||
            (def.actionOffset != NO_ACTION && (action < 0 || action >= (int)def.fightActions.size()))) {
            synced.skipped = "bad state";
            continue;
        }
        // Each game grabs its own Link
        bool localHere = IsIn(def.localActions, ActionOf(actor, def)) || (def.isLocal != nullptr && def.isLocal(actor)) ||
                         (def.npc && IsBusyHere(actor));
        if (localHere || (def.actionOffset != NO_ACTION && IsIn(def.localActions, def.fightActions[action]))) {
            // Its health is still everyone's
            s32 remoteHealth = ReadHealthAt(data.data() + sizeof(ActorBase), def);
            if (def.healthFollowsOwner || remoteHealth < ReadHealth(actor, def)) {
                WriteHealth(actor, def, remoteHealth);
            }
            if (!localHere && def.enterLocal != nullptr) {
                def.enterLocal(actor);
            }
            synced.skipped = "local action";
            continue;
        }
        synced.applied++;
        std::vector<u8> before((u8*)actor, (u8*)actor + def.size);
        ApplySnapshot(actor, def, action, data, anims);
        if (def.onApply != nullptr) {
            def.onApply(actor, before.data());
        }

    }
}

void SendSyncedPacket(const std::string& type, Key key, nlohmann::json payload) {
    payload["type"] = type;
    payload["key"] = key;
    SendToPeers(payload);
}

bool WasHit(Synced& synced) {
    for (size_t i = 0; i < synced.actors.size(); i++) {
        Actor* actor = synced.actors[i];
        const StateSyncDef& def = MemberDef(synced, i);
        if (actor == nullptr || actor->update == nullptr || synced.before[i].size() != def.size) {
            continue;
        }
        const u8* before = synced.before[i].data();
        ActionFunc action = ActionOf(actor, def);
        if ((action != ActionOf((Actor*)before, def) && IsIn(def.hitReactions, action)) ||
            ReadHealth(actor, def) < ReadHealth(before, def) || (def.wasHit != nullptr && def.wasHit(actor, before))) {
            return true;
        }
    }
    return false;
}

// What this game's frame did: a defeat goes to everyone, a hit on another player's fight goes to the room owner
void CheckSynced(Key key, Synced& synced) {
    Actor* leader = Leader(synced);
    if (leader == nullptr) {
        return;
    }
    const StateSyncDef& def = *synced.def;
    if (IsDefeated(leader, def)) {
        if (!synced.defeated) {
            synced.defeated = true;
            SendSyncedPacket(BOSS_DEFEATED, key, nlohmann::json::object());
        }
    } else if (!OwnsActor(leader, key) && IsFighting(leader, def) && WasHit(synced)) {
        // This player hit it: the room owner takes it from here
        nlohmann::json payload;
        payload["hit"] = ++synced.hitSeq;
        payload["members"] = GroupSnapshot(synced);
        SendSyncedPacket(BOSS_HIT, key, std::move(payload));
        synced.holdUntil = sFrame + SYNC_HIT_HOLD;
    }
    Remember(synced);
}

// A peer is in this room, so someone needs its state
bool RoomHasPeer(s8 room) {
    for (auto& [clientId, client] : Anchor::Instance->clients) {
        if (IsPeer(client) && client.curRoomNum == room) {
            return true;
        }
    }
    return false;
}

// The room owner's state for one fight, added to the frame's BOSS_STATE (one packet for all of them)
void AddSyncedState(Key key, Synced& synced, nlohmann::json& states) {
    Actor* leader = Leader(synced);
    if (leader == nullptr || !OwnsActor(leader, key) || !RoomHasPeer(leader->room) ||
        !IsFighting(leader, *synced.def) || IsDefeated(leader, *synced.def) ||
        sFrame % synced.def->sendEvery != 0) {
        return;
    }
    nlohmann::json payload;
    payload["key"] = key;
    payload["seq"] = ++synced.sentSeq;
    payload["members"] = GroupSnapshot(synced);
    if (!synced.hitsTaken.empty()) {
        nlohmann::json acks = nlohmann::json::array();
        for (auto& [clientId, hit] : synced.hitsTaken) {
            acks.push_back({ clientId, hit });
        }
        payload["acks"] = acks;
    }
    states.push_back(std::move(payload));
}

void StartDefeat(Synced& synced, Actor* leader) {
    synced.pendingDefeat = synced.def->defeat != nullptr && !synced.def->defeat(leader);
}

void SyncedPreUpdate(Actor* actor, Key key, const StateSyncDef& def) {
    Synced& synced = sSynced[key];
    synced.updates++;
    synced.def = &def;
    FindMembers(synced, actor);
    if (synced.pendingDefeat && IsFighting(actor, def)) {
        StartDefeat(synced, actor);
    }
}

// Defeated ones are sent again now and then, for anyone who comes into the room later
void SendDefeated() {
    for (auto& [key, synced] : sSynced) {
        if (synced.defeated && IsRoomOccupied(KeyRoom(key))) {
            SendSyncedPacket(BOSS_DEFEATED, key, nlohmann::json::object());
        }
    }
}

void ForgetSyncedInEmptyRooms() {
    std::erase_if(sSynced, [](const auto& entry) {
        return Leader(entry.second) == nullptr && !IsRoomOccupied(KeyRoom(entry.first));
    });
}

// MARK: - Definitions

// clang-format off
const StateSyncDef sGohma = {
    .name = "Gohma",
    .actorId = ACTOR_BOSS_GOMA,
    .size = sizeof(BossGoma),
    .actionOffset = offsetof(BossGoma, actionFunc),
    .fightActions = { ACTION(BossGoma_FloorAttackPosture), ACTION(BossGoma_FloorPrepareAttack),
                      ACTION(BossGoma_FloorAttack), ACTION(BossGoma_FloorDamaged), ACTION(BossGoma_FloorLandStruckDown),
                      ACTION(BossGoma_FloorLand), ACTION(BossGoma_FloorStunned), ACTION(BossGoma_FallJump),
                      ACTION(BossGoma_FallStruckDown), ACTION(BossGoma_CeilingSpawnGohmas),
                      ACTION(BossGoma_CeilingPrepareSpawnGohmas), ACTION(BossGoma_FloorIdle),
                      ACTION(BossGoma_CeilingIdle), ACTION(BossGoma_FloorMain), ACTION(BossGoma_WallClimb),
                      ACTION(BossGoma_CeilingMoveToCenter) },
    .hitReactions = { ACTION(BossGoma_FloorStunned), ACTION(BossGoma_FloorDamaged), ACTION(BossGoma_FallStruckDown) },
    .deathActions = { ACTION(BossGoma_Defeated) },
    .skelAnimes = { offsetof(BossGoma, skelanime) },
    // Not the sub camera or anything only the intro and death use; not the children's states, since each player has
    // their own baby Gohmas
    .fields = { FIELD(BossGoma, frameCount), FIELD(BossGoma, patienceTimer),
                FIELDS(BossGoma, eyeLidBottomRotX, eyeIrisRotY), FIELD(BossGoma, tailLimbsScaleTimers),
                FIELDS(BossGoma, spawnGohmasActionTimer, invincibilityFrames), FIELD(BossGoma, blinkTimer),
                FIELD(BossGoma, lookedAtFrames), FIELD(BossGoma, actionState), FIELD(BossGoma, framesUntilNextAction),
                FIELD(BossGoma, timer), FIELD(BossGoma, sfxFaintTimer), FIELD(BossGoma, tailLimbsScale),
                FIELD(BossGoma, eyeIrisScaleX), FIELD(BossGoma, eyeIrisScaleY), FIELD(BossGoma, currentAnimFrameCount),
                FIELD(BossGoma, mainEnvColor), FIELD(BossGoma, eyeEnvColor) },
    .defeat = [](Actor* actor) {
        // Her own hit handler fires the defeat hook, not her death
        BossGoma_SetupDefeated((BossGoma*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        GameInteractor_ExecuteOnBossDefeat(actor);
        return true;
    },
};

const StateSyncDef sKingDodongo = {
    .name = "King Dodongo",
    .actorId = ACTOR_BOSS_DODONGO,
    .size = sizeof(BossDodongo),
    .actionOffset = offsetof(BossDodongo, actionFunc),
    .fightActions = { ACTION(BossDodongo_Walk), ACTION(BossDodongo_Inhale), ACTION(BossDodongo_BlowFire),
                      ACTION(BossDodongo_Roll), ACTION(BossDodongo_Explode), ACTION(BossDodongo_LayDown),
                      ACTION(BossDodongo_Vulnerable), ACTION(BossDodongo_GetUp), ACTION(BossDodongo_Damaged) },
    // Explode: he swallowed a bomb, which only the game that threw it sees
    .hitReactions = { ACTION(BossDodongo_Explode), ACTION(BossDodongo_Damaged) },
    .deathActions = { ACTION(BossDodongo_DeathCutscene) },
    // A bomb or explosion in his mouth while he breathes in makes him give up and walk on
    .wasHit = [](Actor* actor, const void* before) {
        return ((const BossDodongo*)before)->actionFunc == BossDodongo_Inhale &&
               ((BossDodongo*)actor)->actionFunc == BossDodongo_Walk && ((BossDodongo*)actor)->unk_1DA == 50;
    },
    .skelAnimes = { offsetof(BossDodongo, skelAnime) },
    .health = { offsetof(BossDodongo, health), 2 },
    // Not the cameras, the lava textures or what's worked out from the local Link each frame
    .fields = { FIELDS(BossDodongo, unk_19E, unk_1A2), FIELDS(BossDodongo, numWallCollisions, unk_1B0),
                FIELDS(BossDodongo, unk_1BE, unk_1C0), FIELD(BossDodongo, unk_1C4), FIELD(BossDodongo, unk_1C8),
                FIELDS(BossDodongo, unk_1DA, unk_1DE), FIELDS(BossDodongo, unk_1E4, unk_1EC),
                FIELDS(BossDodongo, unk_1F8, unk_200), FIELD(BossDodongo, unk_208), FIELD(BossDodongo, unk_228),
                FIELDS(BossDodongo, unk_240, unk_244), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    .defeat = [](Actor* actor) {
        // His death cutscene fires the defeat hook
        ((BossDodongo*)actor)->health = 0;
        BossDodongo_SetupDeathCutscene((BossDodongo*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// Phantom Ganon's horse, which carries him through the paintings. Which painting comes next is random, so only the
// room owner picks it: elsewhere the horse waits in the painting it went into until the room owner's state brings it
// out of the next one. The decoy that rides out of another painting at the same time is spawned on every game from
// the room owner's choice, noted in a few bytes the horse doesn't use (0xFF: none).
constexpr u8 PG_NO_DECOY = 0xFF;
constexpr u8 PG_PAINTINGS = 6;

const StateSyncDef sPhantomGanonHorse = {
    .name = "Phantom Ganon's horse",
    .actorId = ACTOR_EN_FHG,
    .size = sizeof(EnfHG),
    .match = [](Actor* actor) { return actor->params < GND_FAKE_BOSS; },
    .actionOffset = offsetof(EnfHG, actionFunc),
    .fightActions = { ACTION(EnfHG_Approach), ACTION(EnfHG_Attack), ACTION(EnfHG_Damage), ACTION(EnfHG_Retreat),
                      ACTION(EnfHG_Done) },
    .hitReactions = { ACTION(EnfHG_Damage) },
    .skelAnimes = { offsetof(EnfHG, skin.skelAnime) },
    // hitTimer: a hit on Phantom Ganon in a painting tells the horse to turn back
    .fields = { FIELD(EnfHG, bossGndInPainting), FIELD(EnfHG, fhgFireKillWarp),
                FIELDS(EnfHG, inPaintingPos, approachRate), FIELDS(EnfHG, gallopTimer, spawnedWarp),
                FIELDS(EnfHG, timers, turnRot), FIELDS(EnfHG, warpColorFilterR, warpColorFilterUnk2),
                FIELD(Actor, scale), FIELD(EnfHG, unk_1E2) },
    .onApply = [](Actor* actor, const void* before) {
        EnfHG* horse = (EnfHG*)actor;
        if (OwnsRoom(actor->room)) {
            return; // A hit from someone else
        }
        if (horse->actionFunc == EnfHG_Retreat && horse->timers[0] < 10) {
            // Not picking a painting of its own: the room owner's next state says which
            horse->timers[0] = 10;
        }
        if (horse->actionFunc == EnfHG_Approach && ((const EnfHG*)before)->actionFunc != EnfHG_Approach &&
            (u8)horse->unk_1E2[0] < PG_PAINTINGS) {
            Actor_SpawnAsChild(&gPlayState->actorCtx, actor, gPlayState, ACTOR_BOSS_GANONDROF, actor->world.pos.x,
                               actor->world.pos.y, actor->world.pos.z, 0, 0, 0,
                               (u8)horse->unk_1E2[0] + GND_FAKE_BOSS);
        }
    },
    .isMember = true,
    .debug = [](Actor* actor) {
        EnfHG* horse = (EnfHG*)actor;
        return nlohmann::json{ { "painting", horse->curPainting }, { "target", horse->targetPainting },
                               { "timer", horse->timers[0] }, { "hitTimer", horse->hitTimer },
                               { "decoy", (u8)horse->unk_1E2[0] } };
    },
    // The decoy riding out with it, if any
    .beforeSnapshot = [](Actor* actor) {
        ((EnfHG*)actor)->unk_1E2[0] = (char)PG_NO_DECOY;
        for (Actor* it = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; it != nullptr; it = it->next) {
            if (it->id == ACTOR_BOSS_GANONDROF && it->params >= GND_FAKE_BOSS && it->parent == actor &&
                it->update != nullptr) {
                ((EnfHG*)actor)->unk_1E2[0] = (char)(it->params - GND_FAKE_BOSS);
            }
        }
    },
};

const StateSyncDef sPhantomGanon = {
    .name = "Phantom Ganon",
    .actorId = ACTOR_BOSS_GANONDROF,
    .size = sizeof(BossGanondrof),
    .match = [](Actor* actor) { return actor->params < GND_FAKE_BOSS; },
    .actionOffset = offsetof(BossGanondrof, actionFunc),
    .fightActions = { ACTION(BossGanondrof_Paintings), ACTION(BossGanondrof_Neutral), ACTION(BossGanondrof_Throw),
                      ACTION(BossGanondrof_Block), ACTION(BossGanondrof_Return), ACTION(BossGanondrof_Charge),
                      ACTION(BossGanondrof_Stunned) },
    .hitReactions = { ACTION(BossGanondrof_Stunned) },
    .deathActions = { ACTION(BossGanondrof_Death) },
    .skelAnimes = { offsetof(BossGanondrof, skelAnime) },
    // Each game rallies its own energy balls, at its own Link, so not the return count they leave
    .fields = { FIELD(BossGanondrof, work), FIELD(BossGanondrof, timers), FIELD(BossGanondrof, shockTimer),
                FIELD(BossGanondrof, flyMode), FIELD(BossGanondrof, fwork), FIELD(Actor, scale),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    // Out of the paintings for good: what his own change to flying does besides the action
    .onApply = [](Actor* actor, const void* before) {
        BossGanondrof* pg = (BossGanondrof*)actor;
        if (pg->flyMode != GND_FLY_PAINTING && ((const BossGanondrof*)before)->flyMode == GND_FLY_PAINTING) {
            pg->colliderBody.dim.radius = 20;
            pg->colliderBody.dim.height = 60;
            pg->colliderBody.dim.yShift = -33;
            actor->naviEnemyId = 0x1A;
        }
    },
    .defeat = [](Actor* actor) {
        // His own hit handler fires the defeat hook, not his death
        actor->colChkInfo.health = 0;
        BossGanondrof_SetupDeath((BossGanondrof*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        GameInteractor_ExecuteOnBossDefeat(actor);
        return true;
    },
    // His own horse, by what it is rather than his child pointer, which in the middle of a frame can be the decoy's
    .members = { { &sPhantomGanonHorse,
                   [](Actor* pg) {
                       for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BG].head; actor != nullptr;
                            actor = actor->next) {
                           if (actor->id == ACTOR_EN_FHG && actor->params < GND_FAKE_BOSS && actor->parent == pg &&
                               actor->update != nullptr) {
                               return actor;
                           }
                       }
                       return (Actor*)nullptr;
                   } } },
};

// Volvagia: the flying body (Boss_Fd) and the head that comes out of the holes (Boss_Fd2), which hand the fight to each
// other through the body's handoffSignal, so they're sent together. The health is the body's.
BossFd2* FindFd2(Actor* fd) {
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (actor->id == ACTOR_BOSS_FD2 && actor->parent == fd && actor->update != nullptr) {
            return (BossFd2*)actor;
        }
    }
    return nullptr;
}

const StateSyncDef sVolvagiaHead = {
    .name = "Volvagia's head",
    .actorId = ACTOR_BOSS_FD2,
    .size = sizeof(BossFd2),
    .actionOffset = offsetof(BossFd2, actionFunc),
    .fightActions = { ACTION(BossFd2_Wait), ACTION(BossFd2_Emerge), ACTION(BossFd2_Idle), ACTION(BossFd2_Burrow),
                      ACTION(BossFd2_BreatheFire), ACTION(BossFd2_ClawSwipe), ACTION(BossFd2_Vulnerable),
                      ACTION(BossFd2_Damaged) },
    .hitReactions = { ACTION(BossFd2_Vulnerable), ACTION(BossFd2_Damaged) },
    .deathActions = { ACTION(BossFd2_Death) },
    .skelAnimes = { offsetof(BossFd2, skelAnime) },
    .fields = { FIELD(BossFd2, work), FIELD(BossFd2, timers), FIELD(BossFd2, fwork), FIELD(BossFd2, eyeState),
                FIELD(BossFd2, jawOpening) },
    .isMember = true,
};

const StateSyncDef sVolvagia = {
    .name = "Volvagia",
    .actorId = ACTOR_BOSS_FD,
    .size = sizeof(BossFd),
    .actionOffset = offsetof(BossFd, actionFunc),
    .fightActions = { ACTION(BossFd_Fly), ACTION(BossFd_Wait) },
    // BossFd_Fly also plays the intro and the end of the death, by its state
    .isFighting = [](Actor* actor) {
        BossFd* fd = (BossFd*)actor;
        BossFd2* fd2 = FindFd2(actor);
        return fd->introState == BFD_CS_NONE && fd2 != nullptr && fd2->deathState == 0 &&
               fd2->actionFunc != BossFd2_Death && (fd->actionFunc == BossFd_Wait || fd->work[BFD_ACTION_STATE] < 200);
    },
    .isDefeated = [](Actor* actor) {
        BossFd2* fd2 = FindFd2(actor);
        return actor->colChkInfo.health == 0 && (fd2 == nullptr || fd2->actionFunc == BossFd2_Death);
    },
    // His flying head takes damage without changing what he does
    .wasHit = [](Actor* actor, const void* before) {
        return ((BossFd*)actor)->work[BFD_DAMAGE_FLASH_TIMER] > ((const BossFd*)before)->work[BFD_DAMAGE_FLASH_TIMER];
    },
    .skelAnimes = { offsetof(BossFd, skelAnimeHead), offsetof(BossFd, skelAnimeRightArm),
                    offsetof(BossFd, skelAnimeLeftArm) },
    // The body follows the head's path, so not the segments; not the intro, the cameras or the effects
    .fields = { FIELDS(BossFd, fireBreathTimer, skinSegments), FIELD(BossFd, fogMode), FIELD(BossFd, work),
                FIELD(BossFd, timers), FIELD(BossFd, fwork), FIELDS(BossFd, targetPosition, holePosition),
                FIELD(BossFd, holeIndex), FIELD(BossFd, eyeState), FIELDS(BossFd, faceExposed, handoffSignal),
                FIELDS(BossFd, flattenMane, jawOpening) },
    .defeat = [](Actor* actor) {
        // The head dies where it is, and the rest of the death (the body's fall, the warp) follows from it. While
        // he's flying, that waits for the head to come out.
        BossFd2* fd2 = FindFd2(actor);
        if (fd2 == nullptr || fd2->actionFunc == BossFd2_Wait) {
            return false;
        }
        actor->colChkInfo.health = 0;
        BossFd2_SetupDeath(fd2, gPlayState);
        fd2->work[FD2_DAMAGE_FLASH_TIMER] = 10;
        fd2->work[FD2_INVINC_TIMER] = 30000;
        Audio_QueueSeqCmd(0x1 << 28 | SEQ_PLAYER_BGM_MAIN << 24 | 0x100FF);
        Enemy_StartFinishingBlow(gPlayState, &fd2->actor);
        // Boss defeat tracking is keyed on the head
        GameInteractor_ExecuteOnBossDefeat(&fd2->actor);
        return true;
    },
    .members = { { &sVolvagiaHead, [](Actor* fd) { return (Actor*)FindFd2(fd); } } },
};

// Bongo Bongo: the head and the two hands, which a hit always changes together, and the hands' shared states
Actor* FindBongoHand(s16 params) {
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (actor->id == ACTOR_BOSS_SST && actor->params == params && actor->update != nullptr) {
            return actor;
        }
    }
    return nullptr;
}

const StateSyncDef sBongoBongoHand = {
    .name = "Bongo Bongo's hand",
    .actorId = ACTOR_BOSS_SST,
    .size = sizeof(BossSst),
    .match = [](Actor* actor) { return actor->params != BONGO_HEAD; },
    .actionOffset = offsetof(BossSst, actionFunc),
    .fightActions = { ACTION(BossSst_HandWait), ACTION(BossSst_HandDownbeat), ACTION(BossSst_HandDownbeatEnd),
                      ACTION(BossSst_HandOffbeat), ACTION(BossSst_HandOffbeatEnd), ACTION(BossSst_HandReadySlam),
                      ACTION(BossSst_HandSlam), ACTION(BossSst_HandEndSlam), ACTION(BossSst_HandReadySweep),
                      ACTION(BossSst_HandSweep), ACTION(BossSst_HandReadyPunch), ACTION(BossSst_HandPunch),
                      ACTION(BossSst_HandReadyClap), ACTION(BossSst_HandClap), ACTION(BossSst_HandEndClap),
                      ACTION(BossSst_HandReadyGrab), ACTION(BossSst_HandGrab), ACTION(BossSst_HandCrush),
                      ACTION(BossSst_HandEndCrush), ACTION(BossSst_HandSwing), ACTION(BossSst_HandRetreat),
                      ACTION(BossSst_HandReel), ACTION(BossSst_HandReadyShake), ACTION(BossSst_HandShake),
                      ACTION(BossSst_HandReadyCharge), ACTION(BossSst_HandFrozen),
                      ACTION(BossSst_HandReadyBreakIce), ACTION(BossSst_HandBreakIce),
                      ACTION(BossSst_HandStunned), ACTION(BossSst_HandDamage), ACTION(BossSst_HandRecover) },
    .hitReactions = { ACTION(BossSst_HandReel), ACTION(BossSst_HandFrozen) },
    // Crushing or swinging this game's own Link
    .localActions = { ACTION(BossSst_HandCrush), ACTION(BossSst_HandSwing) },
    .deathActions = { ACTION(BossSst_HandThrash), ACTION(BossSst_HandDarken), ACTION(BossSst_HandFall),
                      ACTION(BossSst_HandMelt), ACTION(BossSst_HandFinish) },
    .skelAnimes = { offsetof(BossSst, skelAnime) },
    .fields = { FIELDS(BossSst, actionVar, targetRoll), FIELDS(BossSst, radius, center),
                FLAGS(BossSst, colliderJntSph.base.atFlags, AT_ON),
                FLAGS(BossSst, colliderJntSph.base.acFlags, AC_ON | AC_HARD),
                FIELD(BossSst, colliderJntSph.base.colType), FLAGS(BossSst, colliderCyl.base.atFlags, AT_ON),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE) },
    // A hand that let go on the room owner's game lets go of this Link too
    .onApply = [](Actor* actor, const void* before) {
        BossSst* hand = (BossSst*)actor;
        Player* player = GET_PLAYER(gPlayState);
        if (player->actor.parent == actor && hand->actionFunc != BossSst_HandGrab &&
            hand->actionFunc != BossSst_HandClap && hand->actionFunc != BossSst_HandCrush &&
            hand->actionFunc != BossSst_HandSwing) {
            BossSst_HandReleasePlayer(hand, gPlayState, true);
        }
    },
    .isMember = true,
};

const StateSyncDef sBongoBongo = {
    .name = "Bongo Bongo",
    .actorId = ACTOR_BOSS_SST,
    .size = sizeof(BossSst),
    .match = [](Actor* actor) { return actor->params == BONGO_HEAD; },
    .actionOffset = offsetof(BossSst, actionFunc),
    .fightActions = { ACTION(BossSst_HeadNeutral), ACTION(BossSst_HeadWait), ACTION(BossSst_HeadDamagedHand),
                      ACTION(BossSst_HeadReadyCharge), ACTION(BossSst_HeadCharge), ACTION(BossSst_HeadEndCharge),
                      ACTION(BossSst_HeadFrozenHand), ACTION(BossSst_HeadUnfreezeHand),
                      ACTION(BossSst_HeadStunned), ACTION(BossSst_HeadVulnerable), ACTION(BossSst_HeadDamage),
                      ACTION(BossSst_HeadRecover) },
    .hitReactions = { ACTION(BossSst_HeadStunned), ACTION(BossSst_HeadDamage), ACTION(BossSst_HeadDamagedHand) },
    .deathActions = { ACTION(BossSst_HeadDeath), ACTION(BossSst_HeadThrash), ACTION(BossSst_HeadDarken),
                      ACTION(BossSst_HeadFall), ACTION(BossSst_HeadMelt), ACTION(BossSst_HeadFinish) },
    .skelAnimes = { offsetof(BossSst, skelAnime) },
    // The eye can only be hit in some states, which their setups switch on
    .fields = { FIELDS(BossSst, actionVar, timer), FIELD(BossSst, targetYaw), FIELD(BossSst, radius),
                FLAGS(BossSst, colliderCyl.base.acFlags, AC_ON), FIELD(BossSst, colliderCyl.info.bumper.dmgFlags),
                FLAGS(BossSst, colliderItems[0].info.bumperFlags, BUMP_ON | BUMP_HOOKABLE),
                FLAGS(BossSst, colliderItems[10].info.bumperFlags, BUMP_ON | BUMP_HOOKABLE),
                FLAGS(BossSst, colliderJntSph.base.atFlags, AT_ON),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE) },
    .statics = { { [] { return (void*)BossSst_GetHandStates(); }, 2 * sizeof(s32) } },
    .defeat = [](Actor* actor) {
        for (s16 params : { BONGO_LEFT_HAND, BONGO_RIGHT_HAND }) {
            if (Actor* hand = FindBongoHand(params)) {
                if (GET_PLAYER(gPlayState)->actor.parent == hand) {
                    BossSst_HandReleasePlayer((BossSst*)hand, gPlayState, true);
                }
            }
        }
        actor->colChkInfo.health = 0;
        BossSst_HeadSetupDeath((BossSst*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        // His own hit handler fires the defeat hook, not his death
        GameInteractor_ExecuteOnBossDefeat(actor);
        for (s16 params : { BONGO_LEFT_HAND, BONGO_RIGHT_HAND }) {
            if (Actor* hand = FindBongoHand(params)) {
                BossSst_HandSetupDamage((BossSst*)hand);
            }
        }
        return true;
    },
    .members = { { &sBongoBongoHand, [](Actor*) { return FindBongoHand(BONGO_LEFT_HAND); } },
                 { &sBongoBongoHand, [](Actor*) { return FindBongoHand(BONGO_RIGHT_HAND); } } },
};

// Mini-bosses. Their death runs the rest (drop, switch flag) on every game.

const StateSyncDef sIronKnuckle = {
    .name = "Iron Knuckle",
    .actorId = ACTOR_EN_IK,
    .size = sizeof(EnIk),
    .actionOffset = offsetof(EnIk, actionFunc),
    .fightActions = { ACTION(func_80A747C0), ACTION(func_80A7492C), ACTION(func_80A74BA4), ACTION(func_80A74EBC),
                      ACTION(func_80A7510C), ACTION(func_80A75260), ACTION(func_80A7545C), ACTION(func_80A75530),
                      ACTION(func_80A7567C), ACTION(func_80A758B0) },
    .hitReactions = { ACTION(func_80A758B0) },
    .deathActions = { ACTION(func_80A75A38) },
    // Nabooru's intro and defeat are cutscenes with an update of their own
    .isFighting = [](Actor* actor) {
        return actor->update == func_80A75FA0 && ActionIndex(actor, sIronKnuckle) >= 0 &&
               !(actor->params == 0 && actor->colChkInfo.health <= 10);
    },
    .isDefeated = [](Actor* actor) {
        return ((EnIk*)actor)->actionFunc == func_80A75A38 || (actor->params == 0 && actor->colChkInfo.health <= 10);
    },
    // Woken up by a hit, which only the hitter's game sees
    .wasHit = [](Actor* actor, const void* before) {
        return ((EnIk*)actor)->actionFunc == func_80A747C0 && ((EnIk*)actor)->skelAnime.playSpeed != 0.0f &&
               ((const EnIk*)before)->skelAnime.playSpeed == 0.0f;
    },
    .skelAnimes = { offsetof(EnIk, skelAnime) },
    .fields = { FIELDS(EnIk, unk_2F8, unk_300), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    // The armour falls off where the hit that broke it landed, so it's started here too
    .onApply = [](Actor* actor, const void* before) {
        EnIk* ik = (EnIk*)actor;
        if (ik->armorStatusFlag != 0 && ((const EnIk*)before)->armorStatusFlag == 0) {
            BodyBreak_Alloc(&ik->bodyBreak, 3, gPlayState);
        }
    },
    .defeat = [](Actor* actor) {
        if (actor->params == 0) {
            // Nabooru: her own update starts the defeat cutscene
            actor->colChkInfo.health = 10;
            return true;
        }
        actor->colChkInfo.health = 0;
        func_80A7598C((EnIk*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sStalfos = {
    .name = "Stalfos",
    .actorId = ACTOR_EN_TEST,
    .size = sizeof(EnTest),
    .actionOffset = offsetof(EnTest, actionFunc),
    // Not waiting to rise or drop, which each game does when a Link gets near
    .fightActions = { ACTION(EnTest_Idle), ACTION(EnTest_WalkAndBlock), ACTION(func_80860C24), ACTION(func_80860F84),
                      ACTION(EnTest_SlashDown), ACTION(EnTest_SlashDownEnd), ACTION(EnTest_SlashUp),
                      ACTION(EnTest_JumpBack), ACTION(EnTest_Jumpslash), ACTION(EnTest_JumpUp),
                      ACTION(EnTest_StopAndBlock), ACTION(EnTest_IdleFromBlock), ACTION(func_808621D4),
                      ACTION(func_80862418), ACTION(EnTest_Stunned), ACTION(func_808628C8), ACTION(func_80862E6C),
                      ACTION(EnTest_Recoil) },
    .hitReactions = { ACTION(func_808621D4), ACTION(func_80862418), ACTION(EnTest_Stunned) },
    .deathActions = { ACTION(func_80863044), ACTION(func_8086318C), ACTION(func_808633E8) },
    // Its upper body blocks and swings on a skeleton of its own
    .skelAnimes = { offsetof(EnTest, skelAnime), offsetof(EnTest, upperSkelanime) },
    .fields = { FIELD(EnTest, unk_7C8), FIELDS(EnTest, headRot, unk_7DC), FIELDS(EnTest, unk_7DE, lastDamageEffect),
                FIELDS(EnTest, unk_7E4, unk_7EC), FIELD(EnTest, meleeWeaponState), FIELD(Actor, params),
                FIELD(Actor, home.rot.x), FIELD(Actor, scale), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_80862FA8((EnTest*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// Lizalfos and Dinolfos. Dodongo's Cavern's pair take turns to fight, which their overlay keeps in two statics.
const StateSyncDef sLizalfos = {
    .name = "Lizalfos",
    .actorId = ACTOR_EN_ZF,
    .size = sizeof(EnZf),
    .actionOffset = offsetof(EnZf, actionFunc),
    // Not dropping in, which each game does when a Link gets near
    .fightActions = { ACTION(func_80B4543C), ACTION(EnZf_ApproachPlayer), ACTION(EnZf_JumpForward),
                      ACTION(func_80B46098), ACTION(func_80B462E4), ACTION(func_80B463E4), ACTION(EnZf_Slash),
                      ACTION(EnZf_RecoilFromBlockedSlash), ACTION(EnZf_JumpBack), ACTION(EnZf_Stunned),
                      ACTION(EnZf_SheatheSword), ACTION(EnZf_HopAndTaunt), ACTION(EnZf_HopAway),
                      ACTION(EnZf_DrawSword), ACTION(EnZf_Damaged), ACTION(EnZf_JumpUp), ACTION(func_80B483E4),
                      ACTION(EnZf_CircleAroundPlayer) },
    .hitReactions = { ACTION(EnZf_Stunned), ACTION(EnZf_Damaged) },
    .deathActions = { ACTION(EnZf_Die) },
    .skelAnimes = { offsetof(EnZf, skelAnime) },
    .fields = { FIELDS(EnZf, action, hopAnimIndex), FIELDS(EnZf, headRot, alpha), FIELDS(EnZf, unk_408, damageEffect),
                FIELD(Actor, shape.shadowAlpha), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    .statics = { { [] { return (void*)EnZf_GetPairState(0); }, sizeof(s16) },
                 { [] { return (void*)EnZf_GetPairState(1); }, sizeof(s16) } },
    .defeat = [](Actor* actor) {
        // Its death sets the switch flag after the second one of the pair
        actor->colChkInfo.health = 0;
        EnZf_SetupDie((EnZf*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sDeadHand = {
    .name = "Dead Hand",
    .actorId = ACTOR_EN_DH,
    .size = sizeof(EnDh),
    .actionOffset = offsetof(EnDh, actionFunc),
    .fightActions = { ACTION(EnDh_Wait), ACTION(EnDh_Walk), ACTION(EnDh_Retreat), ACTION(EnDh_Attack),
                      ACTION(EnDh_Burrow), ACTION(EnDh_Damage) },
    .hitReactions = { ACTION(EnDh_Damage) },
    .deathActions = { ACTION(EnDh_Death) },
    // Its hands tell it through params when they grab someone or die. Each game has its own hands (they grab their
    // own Link), so that goes to the room owner like a hit.
    .wasHit = [](Actor* actor, const void* before) {
        return actor->params != ((const EnDh*)before)->actor.params && actor->params != ENDH_DEATH;
    },
    .skelAnimes = { offsetof(EnDh, skelAnime) },
    .fields = { FIELDS(EnDh, actionState, drawDirtWave), FIELDS(EnDh, alpha, dirtWavePhase),
                FIELDS(EnDh, dirtWaveSpread, dirtWaveAlpha), FIELD(Actor, params), FIELD(Actor, shape.yOffset),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_REACT_TO_LENS),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnDh_SetupDeath((EnDh*)actor); // Also sinks the hands
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sBari = {
    .name = "Bari",
    .actorId = ACTOR_EN_VALI,
    .size = sizeof(EnVali),
    .actionOffset = offsetof(EnVali, actionFunc),
    .fightActions = { ACTION(EnVali_Lurk), ACTION(EnVali_DropAppear), ACTION(EnVali_FloatIdle),
                      ACTION(EnVali_Attacked), ACTION(EnVali_Retaliate), ACTION(EnVali_MoveArmsDown),
                      ACTION(EnVali_Burnt), ACTION(EnVali_Stunned), ACTION(EnVali_Frozen),
                      ACTION(EnVali_ReturnToLurk) },
    .hitReactions = { ACTION(EnVali_Attacked), ACTION(EnVali_Retaliate), ACTION(EnVali_Burnt),
                      ACTION(EnVali_Stunned), ACTION(EnVali_Frozen) },
    .deathActions = { ACTION(EnVali_DivideAndDie) },
    .skelAnimes = { offsetof(EnVali, skelAnime) },
    .fields = { FIELDS(EnVali, lightningTimer, timer), FIELDS(EnVali, armScale, floatHomeHeight),
                FIELD(Actor, params), FLAGS(EnVali, bodyCollider.base.acFlags, AC_ON),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED), FIELD(Actor, colorFilterParams),
                FIELD(Actor, colorFilterTimer) },
    // Hidden on the ceiling until it drops, which shows it
    .onApply = [](Actor* actor, const void* before) {
        if (((EnVali*)actor)->actionFunc != EnVali_Lurk) {
            actor->draw = EnVali_Draw;
        }
    },
    .defeat = [](Actor* actor) {
        // Splits into Biris on every game
        actor->colChkInfo.health = 0;
        EnVali_SetupDivideAndDie((EnVali*)actor, gPlayState);
        return true;
    },
    .debug = [](Actor* actor) {
        Player* player = GET_PLAYER(gPlayState);
        return nlohmann::json{ { "vy", actor->velocity.y },
                               { "link1", player->stateFlags1 },
                               { "link2", player->stateFlags2 },
                               { "floor", actor->floorHeight },
                               { "flags", actor->flags },
                               { "drawn", actor->isDrawn },
                               { "freeze", actor->freezeTimer },
                               { "dist", actor->xzDistToPlayer } };
    },
};

const StateSyncDef sWolfos = {
    .name = "Wolfos",
    .actorId = ACTOR_EN_WF,
    .size = sizeof(EnWf),
    .actionOffset = offsetof(EnWf, actionFunc),
    // Not EnWf_WaitToAppear: each game's Wolfos comes out when a Link gets near it there
    .fightActions = { ACTION(EnWf_Wait), ACTION(EnWf_RunAtPlayer), ACTION(EnWf_SearchForPlayer),
                      ACTION(EnWf_RunAroundPlayer), ACTION(EnWf_Slash), ACTION(EnWf_RecoilFromBlockedSlash),
                      ACTION(EnWf_BackflipAway), ACTION(EnWf_Stunned), ACTION(EnWf_Damaged),
                      ACTION(EnWf_SomersaultAndAttack), ACTION(EnWf_Blocking), ACTION(EnWf_Sidestep) },
    .hitReactions = { ACTION(EnWf_Stunned), ACTION(EnWf_Damaged) },
    .deathActions = { ACTION(EnWf_Die) },
    .skelAnimes = { offsetof(EnWf, skelAnime) },
    .fields = { FIELD(EnWf, action), FIELDS(EnWf, unk_2E2, runSpeed), FIELD(EnWf, slashStatus),
                FIELDS(EnWf, runAngle, unk_300), FIELD(EnWf, unk_4D4), FIELD(Actor, scale),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED), FIELD(Actor, colorFilterParams),
                FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnWf_SetupDie((EnWf*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sKeese = {
    .name = "Keese",
    .actorId = ACTOR_EN_FIREFLY,
    .size = sizeof(EnFirefly),
    .actionOffset = offsetof(EnFirefly, actionFunc),
    // Not EnFirefly_Perch: each game's takes off when a Link comes near it there
    .fightActions = { ACTION(EnFirefly_FlyIdle), ACTION(EnFirefly_DiveAttack), ACTION(EnFirefly_DisturbDiveAttack), ACTION(EnFirefly_FlyAway), ACTION(EnFirefly_Rebound), ACTION(EnFirefly_Stunned), ACTION(EnFirefly_Fall), ACTION(EnFirefly_FrozenFall), ACTION(EnFirefly_Die) },
    .hitReactions = { ACTION(EnFirefly_Stunned), ACTION(EnFirefly_Fall), ACTION(EnFirefly_FrozenFall) },
    .deathActions = { ACTION(EnFirefly_Fall), ACTION(EnFirefly_FrozenFall), ACTION(EnFirefly_Die) },
    .skelAnimes = { offsetof(EnFirefly, skelAnime) },
    .fields = { FIELDS(EnFirefly, auraType, targetPitch), FIELD(EnFirefly, maxAltitude), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnFirefly_SetupFall((EnFirefly*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sSkulltula = {
    .name = "Skulltula",
    .actorId = ACTOR_EN_ST,
    .size = sizeof(EnSt),
    .actionOffset = offsetof(EnSt, actionFunc),
    // Not waiting on the ceiling: each game's drops when a Link comes under it there
    .fightActions = { ACTION(EnSt_MoveToGround), ACTION(EnSt_WaitOnGround), ACTION(EnSt_LandOnGround), ACTION(EnSt_ReturnToCeiling), ACTION(EnSt_BounceAround), ACTION(EnSt_FinishBouncing), ACTION(EnSt_Die) },
    .deathActions = { ACTION(EnSt_BounceAround), ACTION(EnSt_FinishBouncing), ACTION(EnSt_Die) },
    .skelAnimes = { offsetof(EnSt, skelAnime) },
    .fields = { FIELDS(EnSt, initalYaw, teethB), FIELD(EnSt, ceilingPos), FIELDS(EnSt, colliderScale, swayAngle), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnSt* st = (EnSt*)actor;
        actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        st->groundBounces = 3;
        st->deathTimer = 20;
        actor->gravity = -1.0f;
        st->actionFunc = EnSt_BounceAround;
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sDekuScrub = {
    .name = "Deku Scrub",
    .actorId = ACTOR_EN_DEKUNUTS,
    .size = sizeof(EnDekunuts),
    .match = [](Actor* actor) { return actor->params != 10 /* DEKUNUTS_FLOWER */; },
    .actionOffset = offsetof(EnDekunuts, actionFunc),
    // Not EnDekunuts_Wait: each game's pops out of its flower when a Link comes near it there
    .fightActions = { ACTION(EnDekunuts_LookAround), ACTION(EnDekunuts_Stand), ACTION(EnDekunuts_ThrowNut), ACTION(EnDekunuts_Burrow), ACTION(EnDekunuts_BeginRun), ACTION(EnDekunuts_Run), ACTION(EnDekunuts_Gasp), ACTION(EnDekunuts_BeDamaged), ACTION(EnDekunuts_BeStunned), ACTION(EnDekunuts_Die) },
    .hitReactions = { ACTION(EnDekunuts_BeDamaged), ACTION(EnDekunuts_BeStunned), ACTION(EnDekunuts_Gasp) },
    .deathActions = { ACTION(EnDekunuts_Die) },
    .skelAnimes = { offsetof(EnDekunuts, skelAnime) },
    .fields = { FIELDS(EnDekunuts, playWalkSound, shotsPerRound), FLAGS(EnDekunuts, collider.base.acFlags, AC_ON), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnDekunuts_SetupDie((EnDekunuts*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sTektite = {
    .name = "Tektite",
    .actorId = ACTOR_EN_TITE,
    .size = sizeof(EnTite),
    .actionOffset = offsetof(EnTite, actionFunc),
    .fightActions = { ACTION(EnTite_Idle), ACTION(EnTite_TurnTowardPlayer), ACTION(EnTite_MoveTowardPlayer), ACTION(EnTite_Attack), ACTION(EnTite_Recoil), ACTION(EnTite_Stunned), ACTION(EnTite_FlipOnBack), ACTION(EnTite_FlipUpright), ACTION(EnTite_DeathCry) },
    .hitReactions = { ACTION(EnTite_Recoil), ACTION(EnTite_Stunned), ACTION(EnTite_FlipOnBack) },
    .deathActions = { ACTION(EnTite_DeathCry) },
    .skelAnimes = { offsetof(EnTite, skelAnime) },
    .fields = { FIELDS(EnTite, action, flipState), FIELDS(EnTite, unk_2DC, damageEffect), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnTite_SetupDeathCry((EnTite*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sOctorok = {
    .name = "Octorok",
    .actorId = ACTOR_EN_OKUTA,
    .size = sizeof(EnOkuta),
    .match = [](Actor* actor) { return actor->params == 0; },
    .actionOffset = offsetof(EnOkuta, actionFunc),
    // Not EnOkuta_WaitToAppear: each game's comes up when a Link comes near it there. Its rocks are its own
    .fightActions = { ACTION(EnOkuta_Appear), ACTION(EnOkuta_Hide), ACTION(EnOkuta_WaitToShoot), ACTION(EnOkuta_Shoot), ACTION(EnOkuta_Freeze), ACTION(EnOkuta_WaitToDie), ACTION(EnOkuta_Die) },
    .hitReactions = { ACTION(EnOkuta_Freeze), ACTION(EnOkuta_WaitToDie) },
    .deathActions = { ACTION(EnOkuta_WaitToDie), ACTION(EnOkuta_Die) },
    .skelAnimes = { offsetof(EnOkuta, skelAnime) },
    .fields = { FIELDS(EnOkuta, timer, numShots), FIELDS(EnOkuta, jumpHeight, headScale), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnOkuta_SetupWaitToDie((EnOkuta*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sLikeLike = {
    .name = "Like Like",
    .actorId = ACTOR_EN_RR,
    .size = sizeof(EnRr),
    .actionOffset = offsetof(EnRr, actionFunc),
    // Holding Link, and what it ate, is about this game's own Link
    .fightActions = { ACTION(EnRr_Approach), ACTION(EnRr_Reach), ACTION(EnRr_Retreat), ACTION(EnRr_GrabPlayer), ACTION(EnRr_Damage), ACTION(EnRr_Stunned), ACTION(EnRr_Death) },
    .hitReactions = { ACTION(EnRr_Damage), ACTION(EnRr_Stunned) },
    .localActions = { ACTION(EnRr_GrabPlayer) },
    .deathActions = { ACTION(EnRr_Death) },
    .fields = { FIELDS(EnRr, frameCount, scrollTimer), FIELDS(EnRr, invincibilityTimer, wobbleSizeTarget),
                FIELD(EnRr, bodySegs), FIELDS(EnRr, segMoveRate, shrinkRate), FIELDS(EnRr, reachState, isDead),
                FIELDS(EnRr, retreat, stopScroll), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnRr_SetupDeath((EnRr*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sMoblin = {
    .name = "Moblin",
    .actorId = ACTOR_EN_MB,
    .size = sizeof(EnMb),
    .actionOffset = offsetof(EnMb, actionFunc),
    .fightActions = { ACTION(EnMb_ClubWaitPlayerNear), ACTION(EnMb_ClubAttack), ACTION(EnMb_ClubWaitAfterAttack), ACTION(EnMb_ClubDamaged), ACTION(EnMb_ClubDamagedWhileKneeling), ACTION(EnMb_ClubDead), ACTION(EnMb_SpearGuardLookAround), ACTION(EnMb_SpearGuardWalk), ACTION(EnMb_SpearGuardPrepareAndCharge), ACTION(EnMb_SpearEndChargeQuick), ACTION(EnMb_SpearPatrolTurnTowardsWaypoint), ACTION(EnMb_SpearPatrolWalkTowardsWaypoint), ACTION(EnMb_SpearPatrolPrepareAndCharge), ACTION(EnMb_SpearPatrolImmediateCharge), ACTION(EnMb_SpearPatrolEndCharge), ACTION(EnMb_SpearDamaged), ACTION(EnMb_SpearDead), ACTION(EnMb_Stunned) },
    .hitReactions = { ACTION(EnMb_ClubDamaged), ACTION(EnMb_ClubDamagedWhileKneeling), ACTION(EnMb_SpearDamaged), ACTION(EnMb_Stunned) },
    .deathActions = { ACTION(EnMb_ClubDead), ACTION(EnMb_SpearDead) },
    .skelAnimes = { offsetof(EnMb, skelAnime) },
    .fields = { FIELD(EnMb, damageEffect), FIELD(EnMb, state), FIELDS(EnMb, iceEffectTimer, attack), FIELD(EnMb, waypointPos), FIELDS(EnMb, waypoint, playerDetectionRange), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        if (actor->params == 0) { // ENMB_TYPE_CLUB
            EnMb_SetupClubDead((EnMb*)actor);
        } else {
            EnMb_SetupSpearDead((EnMb*)actor);
        }
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sDodongo = {
    .name = "Dodongo",
    .actorId = ACTOR_EN_DODONGO,
    .size = sizeof(EnDodongo),
    .actionOffset = offsetof(EnDodongo, actionFunc),
    // SwallowBomb: it ate a bomb, which only the game that threw it sees
    .fightActions = { ACTION(EnDodongo_Idle), ACTION(EnDodongo_Walk), ACTION(EnDodongo_SweepTail), ACTION(EnDodongo_BreatheFire), ACTION(EnDodongo_EndBreatheFire), ACTION(EnDodongo_Stunned), ACTION(EnDodongo_SwallowBomb), ACTION(EnDodongo_Death) },
    .hitReactions = { ACTION(EnDodongo_Stunned), ACTION(EnDodongo_SwallowBomb) },
    .deathActions = { ACTION(EnDodongo_Death) },
    .skelAnimes = { offsetof(EnDodongo, skelAnime) },
    .fields = { FIELD(EnDodongo, actionState), FIELDS(EnDodongo, timer, iceTimer), FIELD(EnDodongo, rightFootStep), FIELD(EnDodongo, bodyScale), FIELDS(EnDodongo, bombSmokePrimColor, damageEffect), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnDodongo_SetupDeath((EnDodongo*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sBabyDodongo = {
    .name = "Baby Dodongo",
    .actorId = ACTOR_EN_DODOJR,
    .size = sizeof(EnDodojr),
    .actionOffset = offsetof(EnDodojr, actionFunc),
    // Not EnDodojr_WaitUnderground: each game's comes out when a Link comes near it there
    .fightActions = { ACTION(EnDodojr_EmergeFromGround), ACTION(EnDodojr_CrawlTowardsTarget), ACTION(EnDodojr_JumpAttackBounce), ACTION(EnDodojr_Stunned), ACTION(EnDodojr_StunnedBounce), ACTION(EnDodojr_SwallowBomb), ACTION(EnDodojr_EatBomb), ACTION(EnDodojr_WaitFreezeFrames), ACTION(EnDodojr_StandardDeathBounce), ACTION(EnDodojr_DeathSequence), ACTION(EnDodojr_SwallowedBombDeathBounce), ACTION(EnDodojr_SwallowedBombDeathSequence) },
    .hitReactions = { ACTION(EnDodojr_Stunned), ACTION(EnDodojr_StunnedBounce), ACTION(EnDodojr_SwallowBomb), ACTION(EnDodojr_EatBomb) },
    .deathActions = { ACTION(EnDodojr_WaitFreezeFrames), ACTION(EnDodojr_StandardDeathBounce), ACTION(EnDodojr_DeathSequence), ACTION(EnDodojr_SwallowedBombDeathBounce), ACTION(EnDodojr_SwallowedBombDeathSequence) },
    .skelAnimes = { offsetof(EnDodojr, skelAnime) },
    .fields = { FIELDS(EnDodojr, counter, rootScale), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnDodojr_SetupStandardDeathBounce((EnDodojr*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sBeamos = {
    .name = "Beamos",
    .actorId = ACTOR_EN_VM,
    .size = sizeof(EnVm),
    .actionOffset = offsetof(EnVm, actionFunc),
    .fightActions = { ACTION(EnVm_Wait), ACTION(EnVm_Attack), ACTION(EnVm_Stun), ACTION(EnVm_Die) },
    .hitReactions = { ACTION(EnVm_Stun) },
    .deathActions = { ACTION(EnVm_Die) },
    .skelAnimes = { offsetof(EnVm, skelAnime) },
    .fields = { FIELDS(EnVm, beamSightRange, timer), FIELDS(EnVm, beamScale, beamSpeed), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnVm_SetupDie((EnVm*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sGuay = {
    .name = "Guay",
    .actorId = ACTOR_EN_CROW,
    .size = sizeof(EnCrow),
    .actionOffset = offsetof(EnCrow, actionFunc),
    .fightActions = { ACTION(EnCrow_FlyIdle), ACTION(EnCrow_DiveAttack), ACTION(EnCrow_TurnAway), ACTION(EnCrow_Damaged), ACTION(EnCrow_Die), ACTION(EnCrow_Respawn) },
    .hitReactions = { ACTION(EnCrow_Damaged) },
    .deathActions = { ACTION(EnCrow_Damaged), ACTION(EnCrow_Die) },
    .skelAnimes = { offsetof(EnCrow, skelAnime) },
    .fields = { FIELDS(EnCrow, timer, aimRotY), FLAGS(EnCrow, collider.base.acFlags, AC_ON), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnCrow_SetupDamaged((EnCrow*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sBiri = {
    .name = "Biri",
    .actorId = ACTOR_EN_BILI,
    .size = sizeof(EnBili),
    .actionOffset = offsetof(EnBili, actionFunc),
    .fightActions = { ACTION(EnBili_FloatIdle), ACTION(EnBili_ApproachPlayer), ACTION(EnBili_SetNewHomeHeight), ACTION(EnBili_Climb), ACTION(EnBili_DischargeLightning), ACTION(EnBili_Recoil), ACTION(EnBili_Stunned), ACTION(EnBili_Burnt), ACTION(EnBili_Frozen), ACTION(EnBili_SpawnedFlyApart), ACTION(EnBili_Die) },
    .hitReactions = { ACTION(EnBili_Recoil), ACTION(EnBili_Stunned), ACTION(EnBili_Burnt), ACTION(EnBili_Frozen), ACTION(EnBili_DischargeLightning) },
    .deathActions = { ACTION(EnBili_Die) },
    .skelAnimes = { offsetof(EnBili, skelAnime) },
    .fields = { FIELDS(EnBili, tentaclesTexIndex, timer), FLAGS(EnBili, collider.base.acFlags, AC_ON), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnBili_SetupDie((EnBili*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sGohmaLarva = {
    .name = "Gohma Larva",
    .actorId = ACTOR_EN_GOMA,
    .size = sizeof(EnGoma),
    .match = [](Actor* actor) { return actor->params < 10; },
    .actionOffset = offsetof(EnGoma, actionFunc),
    // Not EnGoma_Egg: each game's egg hatches when a Link comes near it there
    .fightActions = { ACTION(EnGoma_EggFallToGround), ACTION(EnGoma_Hatch), ACTION(EnGoma_Stand), ACTION(EnGoma_ChasePlayer), ACTION(EnGoma_PrepareJump), ACTION(EnGoma_Jump), ACTION(EnGoma_Land), ACTION(EnGoma_Flee), ACTION(EnGoma_Hurt), ACTION(EnGoma_Stunned), ACTION(EnGoma_Die), ACTION(EnGoma_Dead) },
    .hitReactions = { ACTION(EnGoma_Hurt), ACTION(EnGoma_Stunned) },
    .deathActions = { ACTION(EnGoma_Die), ACTION(EnGoma_Dead) },
    .skelAnimes = { offsetof(EnGoma, skelanime) },
    .fields = { FIELDS(EnGoma, slopePitch, shieldKnockbackVel), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnGoma_SetupDie((EnGoma*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sWallmaster = {
    .name = "Wallmaster",
    .actorId = ACTOR_EN_WALLMAS,
    .size = sizeof(EnWallmas),
    .actionOffset = offsetof(EnWallmas, actionFunc),
    // Not waiting to drop: each game's falls on its own Link, and taking Link away is about that Link
    .fightActions = { ACTION(EnWallmas_WaitToDrop), ACTION(EnWallmas_Drop), ACTION(EnWallmas_TakePlayer), ACTION(EnWallmas_Land), ACTION(EnWallmas_Stand), ACTION(EnWallmas_Walk), ACTION(EnWallmas_JumpToCeiling), ACTION(EnWallmas_ReturnToCeiling), ACTION(EnWallmas_TakeDamage), ACTION(EnWallmas_Cooldown), ACTION(EnWallmas_Stun), ACTION(EnWallmas_Die) },
    .hitReactions = { ACTION(EnWallmas_TakeDamage), ACTION(EnWallmas_Stun) },
    .localActions = { ACTION(EnWallmas_WaitToDrop), ACTION(EnWallmas_Drop), ACTION(EnWallmas_TakePlayer) },
    .deathActions = { ACTION(EnWallmas_Die) },
    .skelAnimes = { offsetof(EnWallmas, skelAnime) },
    .fields = { FIELD(EnWallmas, timer), FIELD(EnWallmas, yTarget), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnWallmas_SetupDie((EnWallmas*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sLeever = {
    .name = "Leever",
    .actorId = ACTOR_EN_REEBA,
    .size = sizeof(EnReeba),
    .actionOffset = offsetof(EnReeba, actionfunc),
    // The whole life of one: it surfaces, chases and sinks back in
    .fightActions = { ACTION(EnReeba_SetupSurface), ACTION(EnReeba_Surface), ACTION(EnReeba_Move), ACTION(EnReeba_SetupMoveBig), ACTION(EnReeba_MoveBig), ACTION(EnReeba_Recoiled), ACTION(EnReeba_SetupSink), ACTION(EnReeba_Sink), ACTION(EnReeba_SetupDamaged), ACTION(EnReeba_Damaged), ACTION(EnReeba_SetupStunned), ACTION(EnReeba_Stunned), ACTION(EnReeba_StunRecover), ACTION(EnReeba_StunDie), ACTION(EnReeba_SetupDie), ACTION(EnReeba_Die) },
    .hitReactions = { ACTION(EnReeba_SetupDamaged), ACTION(EnReeba_Damaged), ACTION(EnReeba_SetupStunned), ACTION(EnReeba_Stunned), ACTION(EnReeba_Recoiled) },
    .deathActions = { ACTION(EnReeba_StunDie), ACTION(EnReeba_SetupDie), ACTION(EnReeba_Die) },
    .skelAnimes = { offsetof(EnReeba, skelanime) },
    .fields = { FIELDS(EnReeba, bigLeeverTimer, scale), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnReeba_SetupDie((EnReeba*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sStalchild = {
    .name = "Stalchild",
    .actorId = ACTOR_EN_SKB,
    .size = sizeof(EnSkb),
    .actionOffset = offsetof(EnSkb, actionFunc),
    // Which bones broke off is each game's own (the pieces are allocated there)
    .fightActions = { ACTION(func_80AFCE5C), ACTION(func_80AFCFF0), ACTION(EnSkb_Advance), ACTION(EnSkb_SetupAttack), ACTION(func_80AFD508), ACTION(func_80AFD59C), ACTION(func_80AFD6CC), ACTION(func_80AFD880) },
    .hitReactions = { ACTION(func_80AFD59C), ACTION(func_80AFD6CC) },
    .deathActions = { ACTION(func_80AFD880) },
    .skelAnimes = { offsetof(EnSkb, skelAnime) },
    .fields = { FIELDS(EnSkb, actionState, setColliderAT), FIELD(EnSkb, headlessYawOffset), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_80AFD7B4((EnSkb*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sArmos = {
    .name = "Armos",
    .actorId = ACTOR_EN_AM,
    .size = sizeof(EnAm),
    .match = [](Actor* actor) { return actor->params == ARMOS_ENEMY; },
    .actionOffset = offsetof(EnAm, actionFunc),
    // Asleep too: the room owner's wakes when any Link touches or hits it (below), and everyone's goes with it.
    // It blows up when deathTimer runs out
    .fightActions = { ACTION(EnAm_Sleep), ACTION(EnAm_Lunge), ACTION(EnAm_Cooldown), ACTION(EnAm_RotateToHome), ACTION(EnAm_MoveToHome), ACTION(EnAm_RotateToInit), ACTION(EnAm_Ricochet), ACTION(EnAm_Stunned), ACTION(EnAm_RecoilFromDamage) },
    .hitReactions = { ACTION(EnAm_Stunned), ACTION(EnAm_RecoilFromDamage), ACTION(EnAm_Ricochet) },
    .isDefeated = [](Actor* actor) { return (bool)(((EnAm*)actor)->deathTimer != 0); },
    .skelAnimes = { offsetof(EnAm, skelAnime) },
    .fields = { FIELD(EnAm, behavior), FIELDS(EnAm, unk_258, shakeOrigin), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnAm_SetupRecoilFromDamage((EnAm*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sAnubis = {
    .name = "Anubis",
    .actorId = ACTOR_EN_ANUBICE,
    .size = sizeof(EnAnubice),
    .actionOffset = offsetof(EnAnubice, actionFunc),
    // Not EnAnubice_FindFlameCircles: each game looks for its own fire rings when it spawns
    .fightActions = { ACTION(EnAnubice_Idle), ACTION(EnAnubice_GoToHome), ACTION(EnAnubice_SetupShootFireball), ACTION(EnAnubice_ShootFireball) },
    .deathActions = { ACTION(EnAnubice_SetupDie), ACTION(EnAnubice_Die) },
    .skelAnimes = { offsetof(EnAnubice, skelAnime) },
    .fields = { FIELDS(EnAnubice, timeAlive, focusHeightOffset), FIELDS(EnAnubice, fireballPos, knockbackRecoveryVelocity), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnAnubice_SetupDie((EnAnubice*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sBubble = {
    .name = "Bubble",
    .actorId = ACTOR_EN_BB,
    .size = sizeof(EnBb),
    .match = [](Actor* actor) { return actor->params >= ENBB_GREEN_BIG && actor->params <= ENBB_BLUE; },
    .actionOffset = offsetof(EnBb, actionFunc),
    // Blue, red, white and green ones; a red one's flame trail is each game's own
    .fightActions = { ACTION(EnBb_Blue), ACTION(EnBb_Red), ACTION(EnBb_White), ACTION(EnBb_Green), ACTION(EnBb_Down), ACTION(EnBb_Damage), ACTION(EnBb_Stunned) },
    .hitReactions = { ACTION(EnBb_Damage), ACTION(EnBb_Stunned), ACTION(EnBb_Down) },
    .deathActions = { ACTION(EnBb_Death) },
    .skelAnimes = { offsetof(EnBb, skelAnime) },
    .fields = { FIELDS(EnBb, action, unk_254), FIELDS(EnBb, moveMode, flameScaleX), FIELDS(EnBb, path, flameEnvColor), FIELDS(EnBb, fireIceTimer, dmgEffect), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        if (actor->params == ENBB_RED) {
            EnBb_KillFlameTrail((EnBb*)actor);
        }
        EnBb_SetupDeath((EnBb*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sTorchSlug = {
    .name = "Torch Slug",
    .actorId = ACTOR_EN_BW,
    .size = sizeof(EnBw),
    .actionOffset = offsetof(EnBw, actionFunc),
    .fightActions = { ACTION(func_809CE884), ACTION(func_809CEA24), ACTION(func_809CF7AC), ACTION(func_809CF984), ACTION(func_809CFC4C), ACTION(func_809CFF98), ACTION(func_809D0268), ACTION(func_809D0424), ACTION(func_809D014C) },
    .deathActions = { ACTION(func_809D014C) },
    .skelAnimes = { offsetof(EnBw, skelAnime) },
    .fields = { FIELDS(EnBw, unk_220, unk_224), FIELDS(EnBw, color1, unk_250), FIELDS(EnBw, unk_258, unk_288), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_809D00F4((EnBw*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sWitheredBaba = {
    .name = "Withered Deku Baba",
    .actorId = ACTOR_EN_KAREBABA,
    .size = sizeof(EnKarebaba),
    .actionOffset = offsetof(EnKarebaba, actionFunc),
    // Not waiting in the ground or growing: each game's comes up when a Link comes near it
    .fightActions = { ACTION(EnKarebaba_Awaken), ACTION(EnKarebaba_Upright), ACTION(EnKarebaba_Spin), ACTION(EnKarebaba_Retract), ACTION(EnKarebaba_Dying), ACTION(EnKarebaba_DeadItemDrop), ACTION(EnKarebaba_Dead) },
    .deathActions = { ACTION(EnKarebaba_Dying), ACTION(EnKarebaba_DeadItemDrop), ACTION(EnKarebaba_Dead) },
    .skelAnimes = { offsetof(EnKarebaba, skelAnime) },
    .fields = { FLAGS(EnKarebaba, bodyCollider.base.acFlags, AC_HARD), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnKarebaba_SetupDying((EnKarebaba*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sPoe = {
    .name = "Poe",
    .actorId = ACTOR_EN_POH,
    .size = sizeof(EnPoh),
    .actionOffset = offsetof(EnPoh, actionFunc),
    // Not appearing: each game's shows up by itself. Its soul, after, is each player's own to catch
    .fightActions = { ACTION(func_80ADEAC4), ACTION(EnPoh_Idle), ACTION(func_80ADEC9C), ACTION(EnPoh_Attack), ACTION(func_80ADEECC), ACTION(func_80ADF574), ACTION(func_80ADF5E0), ACTION(EnPoh_Disappear), ACTION(EnPoh_Appear), ACTION(func_80ADF894) },
    .hitReactions = { ACTION(func_80ADEECC) },
    .deathActions = { ACTION(func_80ADF15C), ACTION(EnPoh_Death), ACTION(func_80ADFE28), ACTION(func_80ADFE80), ACTION(func_80AE009C), ACTION(EnPoh_TalkRegular), ACTION(EnPoh_TalkComposer) },
    .skelAnimes = { offsetof(EnPoh, skelAnime) },
    .fields = { FIELDS(EnPoh, unk_194, unk_195), FIELDS(EnPoh, unk_198, unk_19C), FIELDS(EnPoh, lightColor, envColor), FLAGS(EnPoh, colliderCyl.base.acFlags, AC_ON), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_80ADE48C((EnPoh*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sShellBlade = {
    .name = "Shell Blade",
    .actorId = ACTOR_EN_SB,
    .size = sizeof(EnSb),
    .actionOffset = offsetof(EnSb, actionFunc),
    // Not EnSb_WaitClosed: each game's opens up when a Link comes near it. It breaks apart when isDead is set
    .fightActions = { ACTION(EnSb_Open), ACTION(EnSb_WaitOpen), ACTION(EnSb_Lunge), ACTION(EnSb_Bounce), ACTION(EnSb_Cooldown), ACTION(EnSb_TurnAround) },
    .isDefeated = [](Actor* actor) { return (bool)(((EnSb*)actor)->isDead); },
    .skelAnimes = { offsetof(EnSb, skelAnime) },
    .fields = { FIELD(EnSb, behavior), FIELDS(EnSb, timer, bouncesLeft), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnSb* sb = (EnSb*)actor;
        BodyBreak_Alloc(&sb->bodyBreak, 8, gPlayState);
        sb->isDead = true;
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sPeahat = {
    .name = "Peahat",
    .actorId = ACTOR_EN_PEEHAT,
    .size = sizeof(EnPeehat),
    .match = [](Actor* actor) { return actor->params != PEAHAT_TYPE_LARVA; },
    .actionOffset = offsetof(EnPeehat, actionFunc),
    // Not resting on the ground: each game's takes off when a Link comes near it. Its larvae are each game's own
    .fightActions = { ACTION(EnPeehat_Flying_StateRise), ACTION(EnPeehat_Flying_StateFly), ACTION(EnPeehat_Flying_StateLanding), ACTION(EnPeehat_Ground_StateRise), ACTION(EnPeehat_Ground_StateHover), ACTION(EnPeehat_Ground_StateSeekPlayer), ACTION(EnPeehat_Ground_StateReturnHome), ACTION(EnPeehat_Ground_StateLanding), ACTION(EnPeehat_StateAttackRecoil), ACTION(EnPeehat_StateBoomerangStunned), ACTION(EnPeehat_Adult_StateDie), ACTION(EnPeehat_StateExplode) },
    .hitReactions = { ACTION(EnPeehat_Adult_StateDie), ACTION(EnPeehat_StateBoomerangStunned), ACTION(EnPeehat_StateAttackRecoil) },
    .deathActions = { ACTION(EnPeehat_StateExplode) },
    .skelAnimes = { offsetof(EnPeehat, skelAnime) },
    .fields = { FIELDS(EnPeehat, state, isStateDieFirstUpdate), FIELDS(EnPeehat, bladeTip, animTimer), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnPeehat_Adult_SetStateDie((EnPeehat*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sStinger = {
    .name = "Stinger",
    .actorId = ACTOR_EN_WEIYER,
    .size = sizeof(EnWeiyer),
    .actionOffset = offsetof(EnWeiyer, actionFunc),
    // Not EnWeiyer_Inactive: each game's starts swimming when a Link comes near it
    .fightActions = { ACTION(EnWeiyer_FreeSwim), ACTION(EnWeiyer_Attack), ACTION(EnWeiyer_TurnAround), ACTION(EnWeiyer_OutOfWater), ACTION(EnWeiyer_StuckOnFloor), ACTION(EnWeiyer_Hurt), ACTION(EnWeiyer_Stunned), ACTION(EnWeiyer_Die), ACTION(EnWeiyer_Dead) },
    .hitReactions = { ACTION(EnWeiyer_Hurt), ACTION(EnWeiyer_Stunned) },
    .deathActions = { ACTION(EnWeiyer_Die), ACTION(EnWeiyer_Dead) },
    .skelAnimes = { offsetof(EnWeiyer, skelAnime) },
    .fields = { FIELDS(EnWeiyer, timer, targetYaw), FIELDS(EnWeiyer, swimHeight, targetSwimHeight), FLAGS(EnWeiyer, collider.base.acFlags, AC_ON), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnWeiyer_SetupDie((EnWeiyer*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sGerudoFighter = {
    .name = "Gerudo fighter",
    .actorId = ACTOR_EN_GELDB,
    .size = sizeof(EnGeldB),
    .actionOffset = offsetof(EnGeldB, actionFunc),
    // Not EnGeldB_Wait: each game's jumps down when a Link comes near it. The key she drops is each player's own
    .fightActions = { ACTION(EnGeldB_Ready), ACTION(EnGeldB_Advance), ACTION(EnGeldB_Pivot), ACTION(EnGeldB_RollForward), ACTION(EnGeldB_Circle), ACTION(EnGeldB_SpinDodge), ACTION(EnGeldB_Slash), ACTION(EnGeldB_SpinAttack), ACTION(EnGeldB_RollBack), ACTION(EnGeldB_Stunned), ACTION(EnGeldB_Damaged), ACTION(EnGeldB_Jump), ACTION(EnGeldB_Block), ACTION(EnGeldB_Sidestep), ACTION(EnGeldB_Defeated), ACTION(EnGeldB_Flee) },
    .hitReactions = { ACTION(EnGeldB_Stunned), ACTION(EnGeldB_Damaged) },
    .deathActions = { ACTION(EnGeldB_Defeated), ACTION(EnGeldB_Flee) },
    .skelAnimes = { offsetof(EnGeldB, skelAnime) },
    .fields = { FIELD(EnGeldB, action), FIELDS(EnGeldB, unkTimer, approachRate), FIELD(EnGeldB, unkFloat), FIELDS(EnGeldB, meleeWeaponState, spinAttackState), FIELDS(EnGeldB, invisible, blinkState), FIELD(EnGeldB, headRot), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnGeldB_SetupDefeated((EnGeldB*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// Big Octo, in Jabu-Jabu. The platform ride down and his intro are each game's own; the fight is everyone's.
const StateSyncDef sBigOcto = {
    .name = "Big Octo",
    .actorId = ACTOR_EN_BIGOKUTA,
    .size = sizeof(EnBigokuta),
    .actionOffset = offsetof(EnBigokuta, actionFunc),
    .fightActions = { ACTION(func_809BDB90), ACTION(func_809BDC08), ACTION(func_809BDF34), ACTION(func_809BDFC8), ACTION(func_809BE058), ACTION(func_809BE180), ACTION(func_809BE3E4), ACTION(func_809BE4A4), ACTION(func_809BE518), ACTION(func_809BE26C) },
    .hitReactions = { ACTION(func_809BDF34), ACTION(func_809BE058), ACTION(func_809BE180) },
    .deathActions = { ACTION(func_809BE26C) },
    .skelAnimes = { offsetof(EnBigokuta, skelAnime) },
    .fields = { FIELDS(EnBigokuta, unk_194, unk_19A), FLAGS(EnBigokuta, collider.base.acFlags, AC_ON),
                FLAGS(EnBigokuta, cylinder[0].base.atFlags, AT_ON), FIELD(Actor, params), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_809BD5E0((EnBigokuta*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// The Poe Sisters, in the Forest Temple. Meg's copies are each game's own; they follow the real Meg, who's
// everyone's, so they show up where hers do. The flames they steal at the start are each game's cutscene.
const StateSyncDef sPoeSister = {
    .name = "Poe Sister",
    .actorId = ACTOR_EN_PO_SISTERS,
    .size = sizeof(EnPoSisters),
    .actionOffset = offsetof(EnPoSisters, actionFunc),
    .fightActions = { ACTION(func_80ADA4A8), ACTION(func_80ADA530), ACTION(func_80ADA6A0), ACTION(func_80ADA7F0), ACTION(func_80ADA8C0), ACTION(func_80ADA9E8), ACTION(func_80ADAAA4), ACTION(func_80ADAC70), ACTION(func_80ADAD54), ACTION(func_80ADAE6C), ACTION(func_80ADB338), ACTION(func_80ADB4B0), ACTION(func_80ADB51C), ACTION(func_80ADB770), ACTION(func_80ADAFC0), ACTION(func_80ADB17C) },
    .hitReactions = { ACTION(func_80ADAAA4), ACTION(func_80ADAC70) },
    .deathActions = { ACTION(func_80ADAFC0), ACTION(func_80ADB17C) },
    .skelAnimes = { offsetof(EnPoSisters, skelAnime) },
    .fields = { FIELDS(EnPoSisters, unk_196, unk_19C), FIELD(EnPoSisters, unk_22E), FIELD(EnPoSisters, unk_294),
                FIELD(EnPoSisters, collider.base.colType), FLAGS(EnPoSisters, collider.base.acFlags, AC_HARD), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    // Hidden while she waits to come back
    .onApply = [](Actor* actor, const void* before) {
        actor->draw = ((EnPoSisters*)actor)->actionFunc == func_80ADB338 ? nullptr : EnPoSisters_Draw;
    },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        func_80AD99D4((EnPoSisters*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// Flare Dancer's core, which runs around while the dancer is down and takes the hits for it
const StateSyncDef sFlareDancerCore = {
    .name = "Flare Dancer's core",
    .actorId = ACTOR_EN_FW,
    .size = sizeof(EnFw),
    .actionOffset = offsetof(EnFw, actionFunc),
    .fightActions = { ACTION(EnFw_Bounce), ACTION(EnFw_Run), ACTION(EnFw_TurnToParentInitPos), ACTION(EnFw_JumpToParentInitPos) },
    .skelAnimes = { offsetof(EnFw, skelAnime) },
    .fields = { FIELDS(EnFw, bompPos, runRadius), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .isMember = true,
};

Actor* FindFlareDancerCore(Actor* dancer) {
    Actor* core = dancer->child;
    return core != nullptr && core->id == ACTOR_EN_FW && core->update != nullptr ? core : nullptr;
}

constexpr s16 FLARE_DANCER_CORE_DEAD = 0x4000;

// Flare Dancer, in the Fire Temple. Her flames are each game's own.
const StateSyncDef sFlareDancer = {
    .name = "Flare Dancer",
    .actorId = ACTOR_EN_FD,
    .size = sizeof(EnFd),
    .actionOffset = offsetof(EnFd, actionFunc),
    .fightActions = { ACTION(EnFd_Reappear), ACTION(EnFd_SpinAndGrow), ACTION(EnFd_JumpToGround), ACTION(EnFd_Land), ACTION(EnFd_SpinAndSpawnFire), ACTION(EnFd_Run), ACTION(EnFd_WaitForCore) },
    .isDefeated = [](Actor* actor) {
        EnFd* fd = (EnFd*)actor;
        return actor->colChkInfo.health == 0 && fd->actionFunc == EnFd_WaitForCore &&
               ((actor->params & FLARE_DANCER_CORE_DEAD) || fd->spinTimer != 0);
    },
    .skelAnimes = { offsetof(EnFd, skelAnime) },
    .fields = { FIELD(EnFd, coreActive), FIELDS(EnFd, initYawToInitPos, runDir), FIELDS(EnFd, spinTimer, fadeAlpha),
                FIELD(EnFd, corePos), FIELD(Actor, params), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer), FIELD(Actor, scale) },
    .defeat = [](Actor* actor) {
        EnFd* fd = (EnFd*)actor;
        actor->colChkInfo.health = 0;
        Actor* core = FindFlareDancerCore(actor);
        if (core != nullptr && ((EnFw*)core)->actionFunc == EnFw_Run) {
            // Blows up, like when it's hit for the last time here
            if (((EnFw*)core)->explosionTimer == 0) {
                ((EnFw*)core)->explosionTimer = 6;
            }
        } else {
            if (core != nullptr) {
                Actor_Kill(core);
            }
            actor->params |= FLARE_DANCER_CORE_DEAD;
            fd->spinTimer = 0;
            fd->invincibilityTimer = 0;
            fd->actionFunc = EnFd_WaitForCore;
        }
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
    .members = { { &sFlareDancerCore, FindFlareDancerCore,
                   // The room owner's dancer let her core out
                   [](Actor* dancer) {
                       EnFd* fd = (EnFd*)dancer;
                       Actor* core = Actor_SpawnAsChild(&gPlayState->actorCtx, dancer, gPlayState, ACTOR_EN_FW,
                                                        fd->corePos.x, fd->corePos.y, fd->corePos.z, 0,
                                                        dancer->shape.rot.y, 0, fd->runDir);
                       if (core != nullptr) {
                           core->colChkInfo.health = dancer->colChkInfo.health % 8 != 0 ? dancer->colChkInfo.health % 8 : 8;
                           fd->coreActive = true;
                       }
                   },
                   [](Actor* core, Actor* dancer) { Actor_Kill(core); } } },
};

// Dark Link, in the Water Temple. He's built from Link's own code and copies whichever Link he fights, so each
// game fights its own; the damage and the defeat are everyone's.
const StateSyncDef sDarkLink = {
    .name = "Dark Link",
    .actorId = ACTOR_EN_TORCH2,
    .size = sizeof(Player),
    .isLocal = [](Actor* actor) { return true; },
    .isFighting = [](Actor* actor) { return actor->colChkInfo.health != 0; },
    .isDefeated = [](Actor* actor) { return actor->colChkInfo.health == 0; },
    .defeat = [](Actor* actor) {
        EnTorch2_SyncDefeat(actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
    .targetsOwnLink = true,
};

// MARK: Fire Temple

// Platforms are shared, except one this game's Link is standing on: that one moves for that Link (its own code works
// out where from where they stand), and everyone else sees it move with them.
bool NotRiddenHere(Actor* actor) {
    return !DynaPolyActor_IsPlayerOnTop((DynaPolyActor*)actor);
}

// Stone platforms over the lava: the ones that sink or rise when stood on, and the ones that slide back and forth
const StateSyncDef sFireTemplePlatform = {
    .name = "Fire Temple platform",
    .actorId = ACTOR_BG_HIDAN_SIMA,
    .size = sizeof(BgHidanSima),
    .actionOffset = offsetof(BgHidanSima, actionFunc),
    .fightActions = { ACTION(func_8088E518), ACTION(func_8088E5D0), ACTION(func_8088E6D0), ACTION(func_8088E760), ACTION(func_8088E7A8) },
    .isFighting = [](Actor* actor) {
        return NotRiddenHere(actor) && ActionIndex(actor, sFireTemplePlatform) >= 0;
    },
    .fields = { FIELD(BgHidanSima, timer) },
    .npc = true,
    .sendEvery = 2,
};

// The elevator in Flare Dancer's room
const StateSyncDef sFireTempleElevator = {
    .name = "Fire Temple elevator",
    .actorId = ACTOR_BG_HIDAN_SYOKU,
    .size = sizeof(BgHidanSyoku),
    .actionOffset = offsetof(BgHidanSyoku, actionFunc),
    .fightActions = { ACTION(func_8088F4B8), ACTION(func_8088F514), ACTION(func_8088F5A0), ACTION(func_8088F62C) },
    .isFighting = [](Actor* actor) {
        return NotRiddenHere(actor) && ActionIndex(actor, sFireTempleElevator) >= 0;
    },
    .fields = { FIELD(BgHidanSyoku, timer) },
    .npc = true,
    .sendEvery = 2,
};

// The hookshot lift
const StateSyncDef sFireTempleLift = {
    .name = "Fire Temple lift",
    .actorId = ACTOR_BG_HIDAN_FSLIFT,
    .size = sizeof(BgHidanFslift),
    .actionOffset = offsetof(BgHidanFslift, actionFunc),
    .fightActions = { ACTION(BgHidanFslift_Idle), ACTION(BgHidanFslift_Descend), ACTION(BgHidanFslift_Ascend) },
    .isFighting = [](Actor* actor) {
        return NotRiddenHere(actor) && ActionIndex(actor, sFireTempleLift) >= 0;
    },
    .fields = { FIELD(BgHidanFslift, timer) },
    .npc = true,
    .sendEvery = 2,
};

// The wall of fire that chases you down the hallway
const StateSyncDef sFireTempleFireWall = {
    .name = "Fire Temple fire wall",
    .actorId = ACTOR_BG_HIDAN_FWBIG,
    .size = sizeof(BgHidanFwbig),
    .actionOffset = offsetof(BgHidanFwbig, actionFunc),
    .fightActions = { ACTION(BgHidanFwbig_Lower), ACTION(BgHidanFwbig_Move), ACTION(BgHidanFwbig_Rise), ACTION(BgHidanFwbig_WaitForCs), ACTION(BgHidanFwbig_WaitForPlayer), ACTION(BgHidanFwbig_WaitForSwitch), ACTION(BgHidanFwbig_WaitForTimer) },
    .fields = { FIELDS(BgHidanFwbig, direction, timer), FIELD(Actor, scale) },
    .npc = true,
    .sendEvery = 2,
};

// The spinning statue that breathes fire
const StateSyncDef sFireTempleSpinningStatue = {
    .name = "Fire Temple spinning statue",
    .actorId = ACTOR_BG_HIDAN_RSEKIZOU,
    .size = sizeof(BgHidanRsekizou),
    .isFighting = [](Actor* actor) { return true; },
    .fields = { FIELDS(BgHidanRsekizou, bendFrame, burnFrame) },
    .npc = true,
    .sendEvery = 10,
};

// Fire-breathing statues on a timer (the ones that breathe at whoever walks up are each game's own, below)
const StateSyncDef sFireTempleStatue = {
    .name = "Fire Temple statue",
    .actorId = ACTOR_BG_HIDAN_SEKIZOU,
    .size = sizeof(BgHidanSekizou),
    .match = [](Actor* actor) { return ((BgHidanSekizou*)actor)->updateFunc != func_8088D434; },
    .isFighting = [](Actor* actor) { return true; },
    .fields = { FIELDS(BgHidanSekizou, unk_168, unk_170) },
    .npc = true,
    .sendEvery = 10,
};

// MARK: Other dungeons

// Deku Tree: the water and the platforms in the big room
const StateSyncDef sBgYdanHasi = {
    .name = "BgYdanHasi",
    .actorId = ACTOR_BG_YDAN_HASI,
    .size = sizeof(BgYdanHasi),
    .actionOffset = offsetof(BgYdanHasi, actionFunc),
    .fightActions = { ACTION(BgYdanHasi_DecWaterTimer), ACTION(BgYdanHasi_InitWater), ACTION(BgYdanHasi_MoveWater), ACTION(BgYdanHasi_SetupThreeBlocks), ACTION(BgYdanHasi_UpdateFloatingBlock), ACTION(BgYdanHasi_UpdateThreeBlocks) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgYdanHasi) >= 0; },
    .fields = { FIELDS(BgYdanHasi, type, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Deku Tree: the spinning spiked logs and the ladder that drops
const StateSyncDef sBgYdanMaruta = {
    .name = "BgYdanMaruta",
    .actorId = ACTOR_BG_YDAN_MARUTA,
    .size = sizeof(BgYdanMaruta),
    .actionOffset = offsetof(BgYdanMaruta, actionFunc),
    .fightActions = { ACTION(BgYdanMaruta_DoNothing), ACTION(func_808BEFF4), ACTION(func_808BF078), ACTION(func_808BF108), ACTION(func_808BF1EC) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgYdanMaruta) >= 0; },
    .fields = { FIELDS(BgYdanMaruta, switchFlag, unk_16A) },
    .npc = true,
    .sendEvery = 2,
};

// Dodongo's Cavern: the pillar that rises and falls
const StateSyncDef sBgDdanJd = {
    .name = "BgDdanJd",
    .actorId = ACTOR_BG_DDAN_JD,
    .size = sizeof(BgDdanJd),
    .actionOffset = offsetof(BgDdanJd, actionFunc),
    .fightActions = { ACTION(BgDdanJd_Idle), ACTION(BgDdanJd_Move) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgDdanJd) >= 0; },
    .fields = { FIELDS(BgDdanJd, state, targetY) },
    .npc = true,
    .sendEvery = 2,
};

// Jabu-Jabu: the elevator that goes up and down by itself
const StateSyncDef sBgBdanObjects = {
    .name = "BgBdanObjects",
    .actorId = ACTOR_BG_BDAN_OBJECTS,
    .size = sizeof(BgBdanObjects),
    .actionOffset = offsetof(BgBdanObjects, actionFunc),
    .fightActions = { ACTION(BgBdanObjects_ElevatorOscillate) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgBdanObjects) >= 0; },
    .fields = { FIELD(BgBdanObjects, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Forest Temple: the elevator
const StateSyncDef sBgMoriElevator = {
    .name = "BgMoriElevator",
    .actorId = ACTOR_BG_MORI_ELEVATOR,
    .size = sizeof(BgMoriElevator),
    .actionOffset = offsetof(BgMoriElevator, actionFunc),
    .fightActions = { ACTION(BgMoriElevator_MoveAboveGround), ACTION(BgMoriElevator_MoveIntoGround), ACTION(BgMoriElevator_SetPosition), ACTION(BgMoriElevator_WaitAfterInit), ACTION(func_808A2008) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgMoriElevator) >= 0; },
    .fields = { FIELD(BgMoriElevator, targetY), FIELD(BgMoriElevator, unk_172) },
    .npc = true,
    .sendEvery = 2,
};

// Forest Temple: the spinning pillars
const StateSyncDef sBgMoriHashira4 = {
    .name = "BgMoriHashira4",
    .actorId = ACTOR_BG_MORI_HASHIRA4,
    .size = sizeof(BgMoriHashira4),
    .actionOffset = offsetof(BgMoriHashira4, actionFunc),
    .fightActions = { ACTION(BgMoriHashira4_GateOpen), ACTION(BgMoriHashira4_GateWait), ACTION(BgMoriHashira4_PillarsRotate) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgMoriHashira4) >= 0; },
    .fields = { FIELD(BgMoriHashira4, gateTimer) },
    .npc = true,
    .sendEvery = 2,
};

// Forest Temple: the big platform that falls before the Stalfos fight
const StateSyncDef sBgMoriBigst = {
    .name = "BgMoriBigst",
    .actorId = ACTOR_BG_MORI_BIGST,
    .size = sizeof(BgMoriBigst),
    .actionOffset = offsetof(BgMoriBigst, actionFunc),
    .fightActions = { ACTION(BgMoriBigst_Fall), ACTION(BgMoriBigst_Landing), ACTION(BgMoriBigst_StalfosFight), ACTION(BgMoriBigst_StalfosPairFight) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgMoriBigst) >= 0; },
    .fields = { FIELD(BgMoriBigst, waitTimer) },
    .npc = true,
    .sendEvery = 2,
};

// Shadow Temple: the boat
const StateSyncDef sBgHakaShip = {
    .name = "BgHakaShip",
    .actorId = ACTOR_BG_HAKA_SHIP,
    .size = sizeof(BgHakaShip),
    .actionOffset = offsetof(BgHakaShip, actionFunc),
    .fightActions = { ACTION(BgHakaShip_ChildUpdatePosition), ACTION(BgHakaShip_CrashFall), ACTION(BgHakaShip_CrashShake), ACTION(BgHakaShip_CutsceneStationary), ACTION(BgHakaShip_Move), ACTION(BgHakaShip_SetupCrash), ACTION(BgHakaShip_WaitForSong) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgHakaShip) >= 0; },
    .fields = { FIELDS(BgHakaShip, counter, yOffset) },
    .npc = true,
    .sendEvery = 2,
};

// Shadow Temple: the spinning scythes
const StateSyncDef sBgHakaSgami = {
    .name = "BgHakaSgami",
    .actorId = ACTOR_BG_HAKA_SGAMI,
    .size = sizeof(BgHakaSgami),
    .actionOffset = offsetof(BgHakaSgami, actionFunc),
    .fightActions = { ACTION(BgHakaSgami_SetupSpin), ACTION(BgHakaSgami_Spin) },
    .fields = { FIELDS(BgHakaSgami, unk_151, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Shadow Temple and Bottom of the Well: guillotines, spiked crushers, fans and fire walls (the spiked walls that close in on a Link are each game's own)
const StateSyncDef sBgHakaTrap = {
    .name = "BgHakaTrap",
    .actorId = ACTOR_BG_HAKA_TRAP,
    .size = sizeof(BgHakaTrap),
    .actionOffset = offsetof(BgHakaTrap, actionFunc),
    .fightActions = { ACTION(BgHakaTrap_FanBlade_Idle), ACTION(BgHakaTrap_FireBarrier_Idle), ACTION(BgHakaTrap_FireBarrier_UpdateLayout), ACTION(BgHakaTrap_Guillotine_Fall), ACTION(BgHakaTrap_Guillotine_Lift), ACTION(BgHakaTrap_SpikedCrusher_Fall), ACTION(BgHakaTrap_SpikedCrusher_Lift) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgHakaTrap) >= 0; },
    .fields = { FIELDS(BgHakaTrap, timer, unk_16A) },
    .npc = true,
    .sendEvery = 2,
};

// Shadow Temple: invisible moving and spinning platforms, the elevator platform
const StateSyncDef sBgHakaMeganeBG = {
    .name = "BgHakaMeganeBG",
    .actorId = ACTOR_BG_HAKA_MEGANEBG,
    .size = sizeof(BgHakaMeganeBG),
    .actionOffset = offsetof(BgHakaMeganeBG, actionFunc),
    .fightActions = { ACTION(BgHakaMeganeBG_DoNothing), ACTION(BgHakaMeganeBG_ElevatorPlatform_Drop), ACTION(BgHakaMeganeBG_ElevatorPlatform_Raise), ACTION(BgHakaMeganeBG_Gate_Open), ACTION(BgHakaMeganeBG_Gate_WaitForSwitchFlag), ACTION(BgHakaMeganeBG_HiddenMovingPlatform_Idle), ACTION(BgHakaMeganeBG_HiddenMovingPlatform_Move), ACTION(BgHakaMeganeBG_RotatingPlatform_Spin) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgHakaMeganeBG) >= 0; },
    .fields = { FIELD(BgHakaMeganeBG, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Spirit Temple: the lift on the first floor
const StateSyncDef sBgJya1flift = {
    .name = "BgJya1flift",
    .actorId = ACTOR_BG_JYA_1FLIFT,
    .size = sizeof(BgJya1flift),
    .actionOffset = offsetof(BgJya1flift, actionFunc),
    .fightActions = { ACTION(BgJya1flift_DelayMove), ACTION(BgJya1flift_DoNothing), ACTION(BgJya1flift_Move), ACTION(BgJya1flift_WaitForSwitch) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgJya1flift) >= 0; },
    .fields = { FIELDS(BgJya1flift, moveDelay, isMovingDown) },
    .npc = true,
    .sendEvery = 2,
};

// Spirit Temple: the big elevator
const StateSyncDef sBgJyaLift = {
    .name = "BgJyaLift",
    .actorId = ACTOR_BG_JYA_LIFT,
    .size = sizeof(BgJyaLift),
    .actionOffset = offsetof(BgJyaLift, actionFunc),
    .fightActions = { ACTION(BgJyaLift_DelayMove), ACTION(BgJyaLift_Move) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgJyaLift) >= 0; },
    .fields = { FIELD(BgJyaLift, moveDelay) },
    .npc = true,
    .sendEvery = 2,
};

// Spirit Temple: the rolling boulder
const StateSyncDef sBgJyaGoroiwa = {
    .name = "BgJyaGoroiwa",
    .actorId = ACTOR_BG_JYA_GOROIWA,
    .size = sizeof(BgJyaGoroiwa),
    .actionOffset = offsetof(BgJyaGoroiwa, actionFunc),
    .fightActions = { ACTION(BgJyaGoroiwa_Move), ACTION(BgJyaGoroiwa_Wait) },
    .fields = { FIELD(BgJyaGoroiwa, speedFactor), FIELDS(BgJyaGoroiwa, waitTimer, yOffsetSpeed) },
    .npc = true,
    .sendEvery = 2,
};

// Spirit Temple: the sliding walls you climb
const StateSyncDef sBgJyaZurerukabe = {
    .name = "BgJyaZurerukabe",
    .actorId = ACTOR_BG_JYA_ZURERUKABE,
    .size = sizeof(BgJyaZurerukabe),
    .actionOffset = offsetof(BgJyaZurerukabe, actionFunc),
    .fightActions = { ACTION(func_8089B7C4), ACTION(func_8089B870) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgJyaZurerukabe) >= 0; },
    .fields = { FIELDS(BgJyaZurerukabe, unk_168, unk_16E) },
    .npc = true,
    .sendEvery = 2,
};

// Ganon's Castle fire trial: the platforms that sink
const StateSyncDef sBgGndFiremeiro = {
    .name = "BgGndFiremeiro",
    .actorId = ACTOR_BG_GND_FIREMEIRO,
    .size = sizeof(BgGndFiremeiro),
    .actionOffset = offsetof(BgGndFiremeiro, actionFunc),
    .fightActions = { ACTION(BgGndFiremeiro_Rise), ACTION(BgGndFiremeiro_Shake), ACTION(BgGndFiremeiro_Sink) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sBgGndFiremeiro) >= 0; },
    .fields = { FIELD(BgGndFiremeiro, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Platforms that shake and drop when stood on
const StateSyncDef sObjLift = {
    .name = "ObjLift",
    .actorId = ACTOR_OBJ_LIFT,
    .size = sizeof(ObjLift),
    .actionOffset = offsetof(ObjLift, actionFunc),
    .fightActions = { ACTION(ObjLift_Fall), ACTION(ObjLift_Shake), ACTION(ObjLift_Wait) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sObjLift) >= 0; },
    .fields = { FIELDS(ObjLift, shakeOrientation, timer) },
    .npc = true,
    .sendEvery = 2,
};

// Small elevators
const StateSyncDef sObjElevator = {
    .name = "ObjElevator",
    .actorId = ACTOR_OBJ_ELEVATOR,
    .size = sizeof(ObjElevator),
    .actionOffset = offsetof(ObjElevator, actionFunc),
    .fightActions = { ACTION(func_80B92C80), ACTION(func_80B92D44) },
    .isFighting = [](Actor* actor) { return NotRiddenHere(actor) && ActionIndex(actor, sObjElevator) >= 0; },
    .fields = { FIELDS(ObjElevator, unk_168, unk_170) },
    .npc = true,
    .sendEvery = 2,
};

// MARK: Water Temple

// Spikes
const StateSyncDef sSpike = {
    .name = "Spike",
    .actorId = ACTOR_EN_NY,
    .size = sizeof(EnNy),
    .match = [](Actor* actor) { return actor->params == 0; },
    .actionOffset = offsetof(EnNy, actionFunc),
    .fightActions = { ACTION(EnNy_Move), ACTION(EnNy_TurnToStone), ACTION(func_80ABD11C), ACTION(func_80ABCE50), ACTION(func_80ABCE90), ACTION(func_80ABCEEC), ACTION(EnNy_SetupDie), ACTION(EnNy_Die) },
    .deathActions = { ACTION(EnNy_SetupDie), ACTION(EnNy_Die) },
    .fields = { FIELD(EnNy, unk_1CA), FIELDS(EnNy, unk_1CE, unk_1F4), FIELD(Actor, shape.shadowAlpha),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE), FIELD(Actor, colorFilterParams),
                FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        EnNy* spike = (EnNy*)actor;
        actor->colChkInfo.health = 0;
        actor->shape.shadowAlpha = 0;
        actor->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        for (s32 i = 0; i < 8; i++) {
            spike->unk_1F8[i] = actor->world.pos;
        }
        spike->timer = 0;
        actor->update = EnNy_UpdateDeath;
        actor->draw = EnNy_DrawDeathEffect;
        spike->actionFunc = EnNy_SetupDie;
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

// Gorons rolling around Goron City and Death Mountain Trail. One that a player stops (with a bomb) is theirs from
// then on: talking to it and its reward are each player's own.
const StateSyncDef sRollingGoron = {
    .name = "Rolling Goron",
    .actorId = ACTOR_EN_GO2,
    .size = sizeof(EnGo2),
    .match = [](Actor* actor) {
        s16 type = actor->params & 0x1F;
        return type == GORON_CITY_ROLLING_BIG || type == GORON_CITY_LINK || type == GORON_DMT_ROLLING_SMALL;
    },
    .actionOffset = offsetof(EnGo2, actionFunc),
    .fightActions = { ACTION(EnGo2_GoronRollingBigContinueRolling), ACTION(EnGo2_ContinueRolling), ACTION(EnGo2_SlowRolling), ACTION(EnGo2_GroundRolling), ACTION(EnGo2_ReverseRolling) },
    .skelAnimes = { offsetof(EnGo2, skelAnime) },
    .fields = { FIELDS(EnGo2, reverse, unk_216), FIELD(EnGo2, unk_590), FIELD(Actor, shape.yOffset) },
    .npc = true,
    .sendEvery = 2,
};

// Cuccos. One a Link is holding is that game's own until it's thrown.
const StateSyncDef sCucco = {
    .name = "Cucco",
    .actorId = ACTOR_EN_NIW,
    .size = sizeof(EnNiw),
    .actionOffset = offsetof(EnNiw, actionFunc),
    .fightActions = { ACTION(EnNiw_ResetAction), ACTION(func_80AB6324), ACTION(func_80AB63A8), ACTION(func_80AB6450), ACTION(func_80AB6570), ACTION(func_80AB6A38), ACTION(func_80AB6D08), ACTION(func_80AB6EB4), ACTION(func_80AB70F8), ACTION(func_80AB714C), ACTION(func_80AB7204), ACTION(func_80AB7290), ACTION(func_80AB7328) },
    .skelAnimes = { offsetof(EnNiw, skelAnime) },
    .fields = { FIELDS(EnNiw, timer1, unk_308) },
    .npc = true,
    .sendEvery = 2,
};

// Which of its stem's hitboxes are on, and which push Link back
std::vector<SyncField> DekuBabaColliderFields() {
    std::vector<SyncField> fields = { FIELD(EnDekubaba, collider.base.colType),
                                      FLAGS(EnDekubaba, collider.base.acFlags, AC_ON | AC_HARD) };
    for (size_t i = 1; i < ARRAY_COUNT(((EnDekubaba*)nullptr)->colliderElements); i++) {
        size_t element = offsetof(EnDekubaba, colliderElements) + i * sizeof(ColliderJntSphElement);
        fields.push_back(SyncField{ (u16)(element + offsetof(ColliderJntSphElement, info.bumperFlags)), 1, BUMP_ON });
        fields.push_back(SyncField{ (u16)(element + offsetof(ColliderJntSphElement, info.ocElemFlags)), 1, OCELEM_ON });
    }
    return fields;
}

const StateSyncDef sDekuBaba = {
    .name = "Deku Baba",
    .actorId = ACTOR_EN_DEKUBABA,
    .size = sizeof(EnDekubaba),
    .actionOffset = offsetof(EnDekubaba, actionFunc),
    // Not EnDekubaba_Wait: each game's comes up when a Link gets near it there
    .fightActions = { ACTION(EnDekubaba_Grow), ACTION(EnDekubaba_Retract), ACTION(EnDekubaba_DecideLunge),
                      ACTION(EnDekubaba_PrepareLunge), ACTION(EnDekubaba_Lunge), ACTION(EnDekubaba_PullBack),
                      ACTION(EnDekubaba_Recover), ACTION(EnDekubaba_Hit), ACTION(EnDekubaba_StunnedVertical),
                      ACTION(EnDekubaba_Sway), ACTION(EnDekubaba_PrunedSomersault), ACTION(EnDekubaba_ShrinkDie) },
    .hitReactions = { ACTION(EnDekubaba_Hit), ACTION(EnDekubaba_StunnedVertical), ACTION(EnDekubaba_Sway) },
    // Not EnDekubaba_DeadStickDrop: each game turns it into a stick (and not an enemy) itself
    .deathActions = { ACTION(EnDekubaba_PrunedSomersault), ACTION(EnDekubaba_ShrinkDie) },
    .skelAnimes = { offsetof(EnDekubaba, skelAnime) },
    .fields = [] {
        std::vector<SyncField> fields = { FIELDS(EnDekubaba, timer, stemSectionAngle), FIELD(Actor, scale),
                                          FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE),
                                          FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) };
        std::vector<SyncField> colliders = DekuBabaColliderFields();
        fields.insert(fields.end(), colliders.begin(), colliders.end());
        return fields;
    }(),
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnDekubaba_SetupShrinkDie((EnDekubaba*)actor);
        Enemy_StartFinishingBlow(gPlayState, actor);
        return true;
    },
};

const StateSyncDef sRedead = {
    .name = "Redead",
    .actorId = ACTOR_EN_RD,
    .size = sizeof(EnRd),
    .actionOffset = offsetof(EnRd, actionFunc),
    // Not rising from a coffin, which each game does when a Link comes near
    .fightActions = { ACTION(EnRd_Idle), ACTION(EnRd_WalkToPlayer), ACTION(EnRd_WalkToHome),
                      ACTION(EnRd_WalkToParent), ACTION(EnRd_Grab), ACTION(EnRd_AttemptPlayerFreeze),
                      ACTION(EnRd_StandUp), ACTION(EnRd_Crouch), ACTION(EnRd_Damaged), ACTION(EnRd_Stunned) },
    .hitReactions = { ACTION(EnRd_Damaged), ACTION(EnRd_Stunned) },
    // Grabbing and freezing are about this game's own Link
    .localActions = { ACTION(EnRd_Grab), ACTION(EnRd_AttemptPlayerFreeze) },
    .deathActions = { ACTION(EnRd_Dead) },
    .skelAnimes = { offsetof(EnRd, skelAnime) },
    // Not the grab and freeze state, nor the parent it mourns (a pointer)
    .fields = { FIELD(EnRd, isMourning), FIELDS(EnRd, timer, upperBodyYRotation),
                FIELDS(EnRd, alpha, sunsSongStunTimer),
                FIELDS(EnRd, stunnedBySunsSong, damageReaction), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnRd_SetupDead((EnRd*)actor);
        return true;
    },
};

const StateSyncDef sFreezard = {
    .name = "Freezard",
    .actorId = ACTOR_EN_FZ,
    .size = sizeof(EnFz),
    .actionOffset = offsetof(EnFz, actionFunc),
    .fightActions = { ACTION(EnFz_Wait), ACTION(EnFz_Appear), ACTION(EnFz_AimForMove), ACTION(EnFz_MoveTowardsPlayer),
                      ACTION(EnFz_AimForFreeze), ACTION(EnFz_BlowSmoke), ACTION(EnFz_Disappear),
                      ACTION(EnFz_BlowSmokeStationary) },
    .deathActions = { ACTION(EnFz_Melt), ACTION(EnFz_Despawn) },
    // Not the ice smoke, which each game makes for itself
    .fields = { FIELD(EnFz, posOrigin), FIELD(EnFz, counter), FIELD(EnFz, timer), FIELDS(EnFz, isMoving, isFreezing),
                FIELD(EnFz, iceSmokeFreezingSpawnHeight), FIELDS(EnFz, speedXZ, envAlpha),
                FIELDS(EnFz, state, isDespawning), FIELDS(EnFz, wallHitPos, distToTargetSq),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED), FIELD(Actor, colorFilterParams),
                FIELD(Actor, colorFilterTimer) },
    .defeat = [](Actor* actor) {
        actor->colChkInfo.health = 0;
        EnFz_SetupDespawn((EnFz*)actor, gPlayState);
        return true;
    },
};
// Barinade: the body (in the spawn list), the three tethers holding it to the ceiling and the ten Bari that circle it,
// which the body spawns as the fight goes on. Where the fight is (a count of what's been cut and killed), the body's
// stun and phase 4's health are statics of the overlay. The zappers aim at each game's own Link, so they're local.
constexpr u8 BOSSVA_PHASE_DEATH = 18;

Actor* FindBarinadePart(Actor* body, s16 params) {
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (actor->id == ACTOR_BOSS_VA && actor->params == params && actor->parent == body && actor->update != nullptr) {
            return actor;
        }
    }
    return nullptr;
}

// Runs some of the overlay's own code for a transition, keeping the statics as the room owner sent them
template <typename F> void KeepBarinadeStatics(F run) {
    static const u8 sizes[] = { 1, 1, 2, 1, 1 };
    u8 saved[5][2];
    for (int i = 0; i < 5; i++) {
        memcpy(saved[i], BossVa_GetSyncStatic(i), sizes[i]);
    }
    run();
    for (int i = 0; i < 5; i++) {
        memcpy(BossVa_GetSyncStatic(i), saved[i], sizes[i]);
    }
}

const StateSyncDef sBarinadeTether = {
    .name = "Barinade's tether",
    .actorId = ACTOR_BOSS_VA,
    .size = sizeof(BossVa),
    .match = [](Actor* actor) { return actor->params >= BOSSVA_SUPPORT_1 && actor->params <= BOSSVA_SUPPORT_3; },
    .actionOffset = offsetof(BossVa, actionFunc),
    .fightActions = { ACTION(BossVa_SupportAttached), ACTION(BossVa_SupportCut) },
    .hitReactions = { ACTION(BossVa_SupportCut) },
    // Hangs from the body, which places it each frame. Cut on the room owner's game: cut here the same way (its stump,
    // the cut skeleton). Never joined up again.
    .onApply = [](Actor* actor, const void* before) {
        BossVa* tether = (BossVa*)actor;
        if (((const BossVa*)before)->actionFunc == BossVa_SupportCut) {
            tether->actionFunc = BossVa_SupportCut;
        } else if (tether->actionFunc == BossVa_SupportCut) {
            tether->actionFunc = BossVa_SupportAttached;
            KeepBarinadeStatics([&] { BossVa_SetupSupportCut(tether, gPlayState); });
        }
    },
    .isMember = true,
};

const StateSyncDef sBarinadeBari = {
    .name = "Barinade's Bari",
    .actorId = ACTOR_BOSS_VA,
    .size = sizeof(BossVa),
    .match = [](Actor* actor) { return actor->params >= BOSSVA_BARI_UPPER_1 && actor->params <= BOSSVA_BARI_LOWER_5; },
    .actionOffset = offsetof(BossVa, actionFunc),
    .fightActions = { ACTION(BossVa_BariPhase2Attack), ACTION(BossVa_BariPhase3Attack),
                      ACTION(BossVa_BariPhase3Stunned) },
    .hitReactions = { ACTION(BossVa_BariDeath) }, // Killed here
    .deathActions = { ACTION(BossVa_BariDeath) },
    // They circle the body at a radius and speed of their own
    .fields = { FIELDS(BossVa, timer, timer2), FIELDS(BossVa, unk_1A0, unk_1A4), FIELD(BossVa, unk_1AC),
                FIELD(BossVa, unk_1F0), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    .isMember = true,
};

template <s16 P> Actor* FindBarinadePartP(Actor* body) {
    return FindBarinadePart(body, P);
}

// A Bari the room owner has: spawned here when this game skipped the transition that spawns it
template <s16 P> void SpawnBarinadeBari(Actor* body) {
    if (((BossVa*)body)->actionFunc != BossVa_BodyPhase1) {
        BossVa_SpawnPart((BossVa*)body, gPlayState, P);
    }
}

// One the room owner killed: killed here too (which counts it, as the room owner's statics already have)
void RemoveBarinadeBari(Actor* bari, Actor* body) {
    if (((BossVa*)body)->actionFunc != BossVa_BodyPhase1) {
        KeepBarinadeStatics([&] { BossVa_KillBari((BossVa*)bari, gPlayState); });
    }
}

#define BARINADE_BARI(p) { &sBarinadeBari, FindBarinadePartP<p>, SpawnBarinadeBari<p>, RemoveBarinadeBari }

const StateSyncDef sBarinade = {
    .name = "Barinade",
    .actorId = ACTOR_BOSS_VA,
    .size = sizeof(BossVa),
    .match = [](Actor* actor) { return actor->params == BOSSVA_BODY; },
    .actionOffset = offsetof(BossVa, actionFunc),
    .fightActions = { ACTION(BossVa_BodyPhase1), ACTION(BossVa_BodyPhase2), ACTION(BossVa_BodyPhase3),
                      ACTION(BossVa_BodyPhase4) },
    .deathActions = { ACTION(BossVa_BodyDeath) },
    // A hit on the body changes neither its action nor its health: it stuns it (a colour filter) or, in phase 4,
    // makes it invincible for a moment while a static counts down
    .wasHit = [](Actor* actor, const void* before) {
        const BossVa* was = (const BossVa*)before;
        BossVa* body = (BossVa*)actor;
        return body->actionFunc != BossVa_BodyPhase1 && (actor->colorFilterTimer > was->actor.colorFilterTimer ||
                                                         body->invincibilityTimer > was->invincibilityTimer);
    },
    .skelAnimes = { offsetof(BossVa, skelAnime) },
    .fields = { FIELDS(BossVa, invincibilityTimer, timer2), FIELDS(BossVa, unk_1A0, unk_1B0), FIELD(BossVa, headRot),
                FIELD(BossVa, colliderBody.info.bumper.dmgFlags), FIELD(BossVa, colliderBody.dim.radius),
                FIELD(Actor, shape.yOffset), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE),
                FIELD(Actor, colorFilterParams), FIELD(Actor, colorFilterTimer) },
    // Not the Bari a sword hit on the body kills next (a count each game spends on its own Bari)
    .statics = { { [] { return BossVa_GetSyncStatic(0); }, 1, true },
                 { [] { return BossVa_GetSyncStatic(1); }, 1 },
                 { [] { return BossVa_GetSyncStatic(2); }, 2 },
                 { [] { return BossVa_GetSyncStatic(3); }, 1 },
                 { [] { return BossVa_GetSyncStatic(4); }, 1 } },
    // Its phases only go forward; the change to the next one also spawns Bari, which a late state mustn't repeat
    .onApply = [](Actor* actor, const void* before) {
        if (ActionIndex((Actor*)before, sBarinade) > ActionIndex(actor, sBarinade)) {
            ((BossVa*)actor)->actionFunc = ((const BossVa*)before)->actionFunc;
        }
    },
    .defeat = [](Actor* actor) {
        // What the fight did before its end: every tether cut (their deaths are part of the cutscene), every Bari dead
        for (s16 params = BOSSVA_SUPPORT_1; params <= BOSSVA_SUPPORT_3; params++) {
            BossVa* tether = (BossVa*)FindBarinadePart(actor, params);
            if (tether != nullptr && tether->actionFunc == BossVa_SupportAttached) {
                BossVa_SetupSupportCut(tether, gPlayState);
            }
        }
        for (s16 params = BOSSVA_BARI_UPPER_1; params <= BOSSVA_BARI_LOWER_5; params++) {
            BossVa* bari = (BossVa*)FindBarinadePart(actor, params);
            if (bari != nullptr && bari->actionFunc != BossVa_BariDeath) {
                BossVa_KillBari(bari, gPlayState);
            }
        }
        *(u8*)BossVa_GetSyncStatic(0) = BOSSVA_PHASE_DEATH;
        BossVa_SetupBodyDeath((BossVa*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        // Its own hit handler fires the defeat hook, not its death
        GameInteractor_ExecuteOnBossDefeat(actor);
        return true;
    },
    .members = { { &sBarinadeTether, FindBarinadePartP<BOSSVA_SUPPORT_1> },
                 { &sBarinadeTether, FindBarinadePartP<BOSSVA_SUPPORT_2> },
                 { &sBarinadeTether, FindBarinadePartP<BOSSVA_SUPPORT_3> },
                 BARINADE_BARI(BOSSVA_BARI_UPPER_1), BARINADE_BARI(BOSSVA_BARI_UPPER_2),
                 BARINADE_BARI(BOSSVA_BARI_UPPER_3), BARINADE_BARI(BOSSVA_BARI_UPPER_4),
                 BARINADE_BARI(BOSSVA_BARI_UPPER_5), BARINADE_BARI(BOSSVA_BARI_LOWER_1),
                 BARINADE_BARI(BOSSVA_BARI_LOWER_2), BARINADE_BARI(BOSSVA_BARI_LOWER_3),
                 BARINADE_BARI(BOSSVA_BARI_LOWER_4), BARINADE_BARI(BOSSVA_BARI_LOWER_5) },
};

// Morpha: the core (in the spawn list) and its one or two tentacles, which keep their state in work[0] (their action
// function never changes). The core's state values and the cutscene states are local to its overlay.
constexpr s16 MO_CORE_STUNNED = 5;
constexpr s16 MO_CORE_ATTACK = 10;
constexpr s16 MO_CORE_RETREAT = 11;
constexpr s16 MO_TENT_ATTACK = 2;
constexpr s16 MO_TENT_GRAB = 4;
constexpr s16 MO_TENT_SHAKE = 5;
constexpr s16 MO_TENT_CUT = 100;
constexpr s16 MO_TENT_DEATH_START = 200;
constexpr s16 MO_DEATH_START = 100;

bool IsLiveBoss(Actor* actor) {
    for (Actor* it = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; it != nullptr; it = it->next) {
        if (it == actor) {
            return it->update != nullptr;
        }
    }
    return false;
}

// The overlay keeps its tentacles in statics, which outlive them
BossMo* MorphaTentacle(s32 which) {
    BossMo* tent = BossMo_GetTentacle(which);
    return tent != nullptr && IsLiveBoss(&tent->actor) ? tent : nullptr;
}

const StateSyncDef sMorphaTentacle = {
    .name = "Morpha's tentacle",
    .actorId = ACTOR_BOSS_MO,
    .size = sizeof(BossMo),
    .match = [](Actor* actor) { return actor->params == BOSSMO_TENTACLE; },
    // Grabbing and shaking hold this game's own Link, so they're its own
    .isLocal = [](Actor* actor) {
        BossMo* tent = (BossMo*)actor;
        s16 state = tent->work[MO_TENT_ACTION_STATE];
        return tent->csCamera != 0 || state == MO_TENT_GRAB || state == MO_TENT_SHAKE;
    },
    .isFighting = [](Actor* actor) {
        BossMo* tent = (BossMo*)actor;
        s16 state = tent->work[MO_TENT_ACTION_STATE];
        return tent->csCamera == 0 && state != MO_TENT_GRAB && state != MO_TENT_SHAKE && state < MO_TENT_DEATH_START;
    },
    .isDefeated = [](Actor* actor) { return ((BossMo*)actor)->work[MO_TENT_ACTION_STATE] >= MO_TENT_DEATH_START; },
    .wasHit = [](Actor* actor, const void* before) {
        return ((BossMo*)actor)->work[MO_TENT_ACTION_STATE] == MO_TENT_CUT &&
               ((const BossMo*)before)->work[MO_TENT_ACTION_STATE] != MO_TENT_CUT;
    },
    // Its shape: the swing it's doing and how far each segment got. Not the segment positions, worked out from those,
    // nor the grab.
    .fields = { FIELD(BossMo, tent2KillTimer), FIELD(BossMo, tentSpawnPos), FIELDS(BossMo, work, timers),
                FIELD(BossMo, fwork), FIELDS(BossMo, baseAlpha, cutScale), FIELDS(BossMo, flattenRate, waterLevelMod),
                FIELDS(BossMo, baseBubblesTimer, drawActor), FIELD(BossMo, targetPos), FIELD(BossMo, tentRippleSize),
                FIELD(BossMo, tentRot), FIELDS(BossMo, tentMaxAngle, tentPulse), FIELD(Actor, scale),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    .isMember = true,
};

const StateSyncDef sMorpha = {
    .name = "Morpha",
    .actorId = ACTOR_BOSS_MO,
    .size = sizeof(BossMo),
    .match = [](Actor* actor) { return actor->params != BOSSMO_TENTACLE; },
    .isFighting = [](Actor* actor) {
        BossMo* core = (BossMo*)actor;
        s16 state = core->work[MO_TENT_ACTION_STATE];
        // Moving, making a tentacle, under water (after a Link in the water), stunned, in the tentacle, retreating
        return core->csState == 0 && (state == 0 || state == 1 || state == 2 || state == MO_CORE_STUNNED ||
                                      state == MO_CORE_ATTACK || state == MO_CORE_RETREAT);
    },
    .isDefeated = [](Actor* actor) { return ((BossMo*)actor)->csState >= MO_DEATH_START; },
    // Hit with a sword it's stunned, with the hookshot while in the tentacle it lets go: either way it's invincible
    // for a moment
    .wasHit = [](Actor* actor, const void* before) {
        return ((BossMo*)actor)->work[MO_CORE_INVINC_TIMER] > ((const BossMo*)before)->work[MO_CORE_INVINC_TIMER];
    },
    // The water level is the core's (plus what each tentacle pulls it by), and sets the water everyone swims in
    .fields = { FIELD(BossMo, hitCount), FIELDS(BossMo, work, timers), FIELD(BossMo, fwork), FIELD(BossMo, baseAlpha),
                FIELD(BossMo, waterLevel), FIELD(BossMo, drawActor), FIELD(BossMo, targetPos),
                FIELDS(BossMo, tentMaxAngle, tentSpeed), FIELD(Actor, scale),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    .defeat = [](Actor* actor) {
        // What its own hit handler does on the killing blow. Not while a tentacle shakes this game's Link.
        BossMo* core = (BossMo*)actor;
        BossMo* tent1 = MorphaTentacle(0);
        BossMo* tent2 = MorphaTentacle(1);
        if ((tent1 != nullptr && tent1->csCamera != 0) || (tent2 != nullptr && tent2->csCamera != 0)) {
            return false;
        }
        actor->colChkInfo.health = 0;
        Enemy_StartFinishingBlow(gPlayState, actor);
        GameInteractor_ExecuteOnBossDefeat(actor);
        Audio_QueueSeqCmd(0x1 << 28 | SEQ_PLAYER_BGM_MAIN << 24 | 0x100FF);
        core->csState = MO_DEATH_START;
        if (tent1 != nullptr) {
            tent1->drawActor = false;
            tent1->work[MO_TENT_ACTION_STATE] = MO_TENT_DEATH_START;
            tent1->baseAlpha = 0.0f;
        }
        if (tent2 != nullptr) {
            tent2->tent2KillTimer = 1;
        }
        Player* player = GET_PLAYER(gPlayState);
        if (player->actor.parent != nullptr) {
            player->av2.actionVar2 = 0x65;
            player->actor.parent = nullptr;
            player->csAction = 0;
        }
        return true;
    },
    .members = { { &sMorphaTentacle, [](Actor*) { return (Actor*)MorphaTentacle(0); } },
                 { &sMorphaTentacle, [](Actor*) { return (Actor*)MorphaTentacle(1); } } },
    .debug = [](Actor* actor) {
        BossMo* core = (BossMo*)actor;
        return nlohmann::json{ { "state", core->work[MO_TENT_ACTION_STATE] }, { "cs", core->csState },
                               { "invinc", core->work[MO_CORE_INVINC_TIMER] } };
    },
};

// Twinrova: Koume and Kotake fight first, hitting each other with the beams Link reflects (their health counts the
// hits, up), then merge into Twinrova in a cutscene each game plays by itself. Twinrova (in the spawn list) leads both
// halves; while the sisters fight she waits out of sight.
constexpr s16 TW_SISTER_KOTAKE = 0;
constexpr s16 TW_SISTER_KOUME = 1;
constexpr s16 TW_MERGED = 2;

Actor* TwinrovaSister(s16 params) {
    BossTw* sister = BossTw_GetSister(params);
    return sister != nullptr && IsLiveBoss(&sister->actor) ? &sister->actor : nullptr;
}

const StateSyncDef sTwinrovaSister = {
    .name = "Twinrova's sister",
    .actorId = ACTOR_BOSS_TW,
    .size = sizeof(BossTw),
    .match = [](Actor* actor) { return actor->params == TW_SISTER_KOTAKE || actor->params == TW_SISTER_KOUME; },
    .actionOffset = offsetof(BossTw, actionFunc),
    .fightActions = { ACTION(BossTw_FlyTo), ACTION(BossTw_TurnToPlayer), ACTION(BossTw_ShootBeam),
                      ACTION(BossTw_FinishBeamShoot), ACTION(BossTw_HitByBeam), ACTION(BossTw_Laugh),
                      ACTION(BossTw_Spin) },
    .hitReactions = { ACTION(BossTw_HitByBeam) },
    // Each game's beam aims at its own Link, who reflects it with their own shield
    .localActions = { ACTION(BossTw_ShootBeam) },
    .enterLocal = [](Actor* actor) { BossTw_SetupShootBeam((BossTw*)actor, gPlayState); },
    .deathActions = { ACTION(BossTw_DeathCS) },
    .wasHit = [](Actor* actor, const void* before) {
        return actor->colChkInfo.health > ((const BossTw*)before)->actor.colChkInfo.health;
    },
    .skelAnimes = { offsetof(BossTw, skelAnime) },
    .healthFollowsOwner = true,
    .fields = { FIELDS(BossTw, work, workf), FIELD(BossTw, targetPos), FIELD(BossTw, rotateSpeed),
                FIELD(BossTw, scepterAlpha), FIELD(BossTw, visible), FIELD(BossTw, unk_5F8),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    .isMember = true,
};

const StateSyncDef sTwinrova = {
    .name = "Twinrova",
    .actorId = ACTOR_BOSS_TW,
    .size = sizeof(BossTw),
    .match = [](Actor* actor) { return actor->params == TW_MERGED; },
    .actionOffset = offsetof(BossTw, actionFunc),
    .fightActions = { ACTION(BossTw_Wait), ACTION(BossTw_TwinrovaFly), ACTION(BossTw_TwinrovaArriveAtTarget),
                      ACTION(BossTw_TwinrovaChargeBlast), ACTION(BossTw_TwinrovaShootBlast),
                      ACTION(BossTw_TwinrovaDoneBlastShoot), ACTION(BossTw_TwinrovaStun),
                      ACTION(BossTw_TwinrovaGetUp), ACTION(BossTw_TwinrovaSpin), ACTION(BossTw_TwinrovaLaugh) },
    // A charged shield blast stuns her (only then do swords hurt her)
    .hitReactions = { ACTION(BossTw_TwinrovaStun) },
    .deathActions = { ACTION(BossTw_TwinrovaDeathCS) },
    .skelAnimes = { offsetof(BossTw, skelAnime) },
    .fields = { FIELDS(BossTw, work, workf), FIELD(BossTw, csState1), FIELD(BossTw, targetPos),
                FIELD(BossTw, rotateSpeed), FIELD(BossTw, visible), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    // Which blast she throws: each game spawns its own (aimed at its own Link), of the same kind
    .statics = { { [] { return (void*)BossTw_GetBlastState(0); }, 1 },
                 { [] { return (void*)BossTw_GetBlastState(1); }, 1 },
                 { [] { return (void*)BossTw_GetBlastState(2); }, 1 } },
    // Never into or out of the sisters' half: the merge between them is each game's own cutscene
    .onApply = [](Actor* actor, const void* before) {
        if ((((const BossTw*)before)->actionFunc == BossTw_Wait) != (((BossTw*)actor)->actionFunc == BossTw_Wait)) {
            memcpy((void*)actor, before, sizeof(BossTw));
        }
    },
    .defeat = [](Actor* actor) {
        if (((BossTw*)actor)->actionFunc == BossTw_Wait) {
            return false; // Not merged here yet
        }
        actor->colChkInfo.health = 0;
        BossTw_TwinrovaSetupDeathCS((BossTw*)actor, gPlayState);
        Enemy_StartFinishingBlow(gPlayState, actor);
        Audio_PlayActorSound2(actor, NA_SE_EN_TWINROBA_YOUNG_DEAD);
        GameInteractor_ExecuteOnBossDefeat(actor);
        return true;
    },
    .members = { { &sTwinrovaSister, [](Actor*) { return TwinrovaSister(TW_SISTER_KOTAKE); } },
                 { &sTwinrovaSister, [](Actor*) { return TwinrovaSister(TW_SISTER_KOUME); } } },
};

// Ganondorf. His light ball is one for everyone (see Ganondorf's light ball, below).
const StateSyncDef sGanondorf = {
    .name = "Ganondorf",
    .actorId = ACTOR_BOSS_GANON,
    .size = sizeof(BossGanon),
    // Not his light balls and lightning (0x64 and up), nor the one at the top of the collapsing tower (1)
    .match = [](Actor* actor) { return actor->params < 0x64 && actor->params != 1; },
    .actionOffset = offsetof(BossGanon, actionFunc),
    .fightActions = { ACTION(BossGanon_Wait), ACTION(BossGanon_ChargeLightBall), ACTION(BossGanon_PlayTennis),
                      ACTION(BossGanon_PoundFloor), ACTION(BossGanon_ChargeBigMagic), ACTION(BossGanon_Block),
                      ACTION(BossGanon_HitByLightBall), ACTION(BossGanon_Vulnerable), ACTION(BossGanon_Damaged) },
    .hitReactions = { ACTION(BossGanon_HitByLightBall), ACTION(BossGanon_Vulnerable), ACTION(BossGanon_Damaged) },
    .deathActions = { ACTION(BossGanon_DeathAndTowerCutscene) },
    .skelAnimes = { offsetof(BossGanon, skelAnime) },
    // Not the floor tiles' collapse (a random pattern each game runs by itself), the shock on the local Link, nor the
    // cutscenes
    .fields = { FIELD(BossGanon, legSwayEnabled), FIELD(BossGanon, envLightMode),
                FIELDS(BossGanon, unk_1A2, triforceType), FIELD(BossGanon, timers),
                FIELDS(BossGanon, unk_1C2, screenFlashTimer), FIELD(BossGanon, fwork),
                FIELDS(BossGanon, handLightBallScale, unk_258), FIELDS(BossGanon, unk_26C, unk_270),
                FIELDS(BossGanon, unk_278, unk_290), FIELD(BossGanon, unk_2D0), FIELD(BossGanon, unk_2D4),
                FIELD(BossGanon, shockGlow), FIELD(BossGanon, unk_508), FIELD(BossGanon, lensFlareMode),
                FIELD(BossGanon, lensFlareTimer), FIELD(BossGanon, lensFlareScale), FIELD(BossGanon, useOpenHand),
                FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    // Only the room owner's pound drops floor tiles (a random pattern), which then fall on everyone's game
    .onApply = [](Actor* actor, const void* before) { ((BossGanon*)actor)->unk_19E = 4; },
    .defeat = [](Actor* actor) {
        // What his own hit handler does on the killing blow. His death needs its animation object, which may still be
        // loading.
        BossGanon* gdf = (BossGanon*)actor;
        BossGanon_SetupDeathCutscene(gdf, gPlayState);
        if (gdf->actionFunc != BossGanon_DeathAndTowerCutscene) {
            return false;
        }
        actor->colChkInfo.health = 0;
        Audio_PlayActorSound2(actor, NA_SE_EN_GANON_DEAD);
        Audio_PlayActorSound2(actor, NA_SE_EN_GANON_DD_THUNDER);
        Audio_QueueSeqCmd(0x100100FF);
        gdf->screenFlashTimer = 4;
        GameInteractor_ExecuteOnBossDefeat(actor);
        return true;
    },
};

// Ganon. Knocked down, he waits for each player to pick up their own Master Sword (each game plays that part by
// itself, from when the room owner's goes down). He goes after the nearest Link, so whoever is behind him can go for
// his tail.
const StateSyncDef sGanon = {
    .name = "Ganon",
    .actorId = ACTOR_BOSS_GANON2,
    .size = sizeof(BossGanon2),
    .actionOffset = offsetof(BossGanon2, actionFunc),
    .fightActions = { ACTION(func_808FFDB0), ACTION(func_808FFEBC), ACTION(func_808FFFE0), ACTION(func_80900104),
                      ACTION(func_8090026C), ACTION(func_80900344), ACTION(func_80900650), ACTION(func_80900890) },
    .hitReactions = { ACTION(func_808FFFE0), ACTION(func_80900104), ACTION(func_8090026C), ACTION(func_80900890) },
    .localActions = { ACTION(func_80900890) },
    .enterLocal = [](Actor* actor) { func_80900818((BossGanon2*)actor, gPlayState); },
    .deathActions = { ACTION(func_8090120C) },
    .skelAnimes = { offsetof(BossGanon2, skelAnime) },
    // Not whether this game's Link has the sword back, nor which of his parts faces this game's Link
    .fields = { FIELDS(BossGanon2, unk_194, unk_19C), FIELD(BossGanon2, unk_1A2), FIELD(BossGanon2, unk_1AC),
                FIELDS(BossGanon2, unk_224, unk_228), FIELD(BossGanon2, unk_30C), FIELD(BossGanon2, unk_311),
                FIELD(BossGanon2, unk_316), FIELDS(BossGanon2, unk_31A, unk_324), FIELD(BossGanon2, unk_336),
                FIELD(BossGanon2, unk_338), FIELDS(BossGanon2, unk_342, unk_346), FIELDS(BossGanon2, unk_35C, unk_370),
                FIELDS(BossGanon2, unk_390, unk_392), FLAGS(Actor, flags, ACTOR_FLAG_ATTENTION_ENABLED) },
    .defeat = [](Actor* actor) {
        // He falls, and each game's Link finishes him with their own sword (which fires the defeat hook)
        actor->colChkInfo.health = 0;
        func_80901020((BossGanon2*)actor, gPlayState);
        return true;
    },
    .debug = [](Actor* actor) {
        BossGanon2* ganon = (BossGanon2*)actor;
        Player* player = GET_PLAYER(gPlayState);
        return nlohmann::json{ { "cs", ganon->csState },
                               { "csTimer", ganon->csTimer },
                               { "linkState1", player->stateFlags1 },
                               { "linkCsAction", player->csAction },
                               { "freeze", actor->freezeTimer } };
    },
};

// MARK: - People and animals

/**
 * Some townspeople and animals walk paths or wander about at random. The room owner sends where they are and what
 * they're doing (a few times a second; they walk on by themselves in between), so everyone sees them in the same
 * place. Only while they walk, wait or wander: talking to one, picking one up and the cutscenes they're in are each
 * game's own (see StateSyncDef::npc).
 */
const StateSyncDef sMarketWalker = {
    .name = "Townsperson",
    .actorId = ACTOR_EN_HY,
    .size = sizeof(EnHy),
    .actionOffset = offsetof(EnHy, actionFunc),
    // Walking a loop, or pacing up and down once a Link has come near
    .fightActions = { ACTION(EnHy_Walk), ACTION(EnHy_Pace) },
    .isFighting = [](Actor* actor) {
        return ActionIndex(actor, sMarketWalker) >= 0 && ((EnHy*)actor)->interactInfo.talkState == 0;
    },
    .skelAnimes = { offsetof(EnHy, skelAnime) },
    .fields = { FIELD(EnHy, pathReverse), FIELD(EnHy, waypoint) },
    .npc = true,
    .sendEvery = 3,
};

const StateSyncDef sCarpenter = {
    .name = "Carpenter",
    .actorId = ACTOR_EN_DAIKU_KAKARIKO,
    .size = sizeof(EnDaikuKakariko),
    .actionOffset = offsetof(EnDaikuKakariko, actionFunc),
    .fightActions = { ACTION(EnDaikuKakariko_Wait), ACTION(EnDaikuKakariko_Run),
                      ACTION(EnDaikuKakariko_StopRunning) },
    .isFighting = [](Actor* actor) {
        return ActionIndex(actor, sCarpenter) >= 0 && ((EnDaikuKakariko*)actor)->talkState == 0;
    },
    .skelAnimes = { offsetof(EnDaikuKakariko, skelAnime) },
    .fields = { FIELDS(EnDaikuKakariko, waypoint, currentAnimIndex), FIELDS(EnDaikuKakariko, pathContinue, run),
                FIELD(EnDaikuKakariko, timer) },
    .npc = true,
    .sendEvery = 3,
};

const StateSyncDef sGraveyardKid = {
    .name = "Graveyard kid",
    .actorId = ACTOR_EN_CS,
    .size = sizeof(EnCs),
    .actionOffset = offsetof(EnCs, actionFunc),
    .fightActions = { ACTION(EnCs_Walk), ACTION(EnCs_Wait) },
    .isFighting = [](Actor* actor) { return ActionIndex(actor, sGraveyardKid) >= 0 && ((EnCs*)actor)->talkState == 0; },
    .skelAnimes = { offsetof(EnCs, skelAnime) },
    .fields = { FIELDS(EnCs, waypoint, walkSpeed), FIELD(EnCs, currentAnimIndex) },
    .npc = true,
    .sendEvery = 3,
};

const StateSyncDef sRunningMan = {
    .name = "Running Man",
    .actorId = ACTOR_EN_MM,
    .size = sizeof(EnMm),
    .actionOffset = offsetof(EnMm, actionFunc),
    // Running his path, sitting down and getting up, waiting (not talking about masks)
    .fightActions = { ACTION(func_80AAE294), ACTION(func_80AAE224), ACTION(func_80AAE50C), ACTION(func_80AAE598) },
    .skelAnimes = { offsetof(EnMm, skelAnime) },
    .fields = { FIELDS(EnMm, waypoint, speedXZ), FIELD(EnMm, curAnimIndex), FIELD(EnMm, sitTimer) },
    .npc = true,
    .sendEvery = 3,
};

const StateSyncDef sDog = {
    .name = "Dog",
    .actorId = ACTOR_EN_DOG,
    .size = sizeof(EnDog),
    .actionOffset = offsetof(EnDog, actionFunc),
    // Not one following a Link (who's carrying it to its owner, on their own game)
    .fightActions = { ACTION(EnDog_FollowPath), ACTION(EnDog_ChooseMovement), ACTION(EnDog_Wait) },
    .skelAnimes = { offsetof(EnDog, skelAnime) },
    .fields = { FIELD(EnDog, reverse), FIELD(EnDog, waypoint), FIELD(EnDog, behaviorTimer),
                FIELDS(EnDog, nextBehavior, behavior) },
    .npc = true,
    .sendEvery = 3,
};

// The horses wandering Lon Lon Ranch (not the ones standing in their stalls, which stay put). They keep what they're
// doing in a number, not an action function.
constexpr s32 HORSE_NORMAL_WAIT_CLONE = 3;

const StateSyncDef sRanchHorse = {
    .name = "Horse",
    .actorId = ACTOR_EN_HORSE_NORMAL,
    .size = sizeof(EnHorseNormal),
    .isFighting = [](Actor* actor) { return ((EnHorseNormal*)actor)->action != HORSE_NORMAL_WAIT_CLONE; },
    .skelAnimes = { offsetof(EnHorseNormal, skin.skelAnime) },
    .fields = { FIELDS(EnHorseNormal, action, animationIdx), FIELD(EnHorseNormal, unk_1E4),
                FIELDS(EnHorseNormal, unk_218, unk_220), FIELD(EnHorseNormal, waypoint) },
    .npc = true,
    .sendEvery = 1, // They gallop: every frame, or they drift apart between states
};
// clang-format on

const std::vector<const StateSyncDef*>& StateSyncDefs() {
    static const std::vector<const StateSyncDef*> defs = {
        &sGohma,
        &sDekuBaba,
        &sCucco,
        &sFireTemplePlatform,
        &sFireTempleElevator,
        &sFireTempleLift,
        &sFireTempleFireWall,
        &sFireTempleSpinningStatue,
        &sFireTempleStatue,
        &sSpike,
        &sBgYdanHasi,
        &sBgYdanMaruta,
        &sBgDdanJd,
        &sBgBdanObjects,
        &sBgMoriElevator,
        &sBgMoriHashira4,
        &sBgMoriBigst,
        &sBgHakaShip,
        &sBgHakaSgami,
        &sBgHakaTrap,
        &sBgHakaMeganeBG,
        &sBgJya1flift,
        &sBgJyaLift,
        &sBgJyaGoroiwa,
        &sBgJyaZurerukabe,
        &sBgGndFiremeiro,
        &sObjLift,
        &sObjElevator,
        &sRollingGoron,
        &sBigOcto,
        &sPoeSister,
        &sFlareDancer,
        &sFlareDancerCore,
        &sDarkLink,
        &sLeever,
        &sStalchild,
        &sArmos,
        &sAnubis,
        &sBubble,
        &sTorchSlug,
        &sWitheredBaba,
        &sPoe,
        &sShellBlade,
        &sPeahat,
        &sStinger,
        &sGerudoFighter,
        &sKeese,
        &sSkulltula,
        &sDekuScrub,
        &sTektite,
        &sOctorok,
        &sLikeLike,
        &sMoblin,
        &sDodongo,
        &sBabyDodongo,
        &sBeamos,
        &sGuay,
        &sBiri,
        &sGohmaLarva,
        &sWallmaster,
        &sKingDodongo,
        &sPhantomGanon,
        &sPhantomGanonHorse,
        &sVolvagia,
        &sVolvagiaHead,
        &sBongoBongo,
        &sBongoBongoHand,
        &sBarinade,
        &sBarinadeTether,
        &sBarinadeBari,
        &sMorpha,
        &sMorphaTentacle,
        &sTwinrova,
        &sTwinrovaSister,
        &sGanondorf,
        &sGanon,
        &sMarketWalker,
        &sCarpenter,
        &sGraveyardKid,
        &sRunningMan,
        &sDog,
        &sRanchHorse,
        &sIronKnuckle,
        &sStalfos,
        &sLizalfos,
        &sDeadHand,
        &sBari,
        &sWolfos,
        &sRedead,
        &sFreezard,
    };
    return defs;
}

// MARK: - Broken by someone else

// Walls, pillars and steps that something breaks or knocks down set a switch flag, but only look at it when they
// spawn. When another player's flag comes in, this game's copy goes the same way, by its own code where it can.
bool IsFlagBreakable(Actor* actor) {
    switch (actor->id) {
        case ACTOR_BG_BOMBWALL:
        case ACTOR_BG_BREAKWALL:
        case ACTOR_BG_MIZU_BWALL:
        case ACTOR_BG_HIDAN_HROCK:
        case ACTOR_BG_HIDAN_HAMSTEP:
        case ACTOR_BG_HIDAN_KOWARERUKABE:
        case ACTOR_BG_HIDAN_DALM:
        case ACTOR_DOOR_SHUTTER:
        case ACTOR_EN_DOOR:
        case ACTOR_BG_ICE_SHELTER:
        case ACTOR_BG_HAKA_ZOU:
        case ACTOR_BG_JYA_BOMBIWA:
        case ACTOR_BG_JYA_BOMBCHUIWA:
        case ACTOR_BG_JYA_MEGAMI:
        case ACTOR_BG_YDAN_SP:
        case ACTOR_BG_DDAN_KD:
        case ACTOR_BG_DODOAGO:
        case ACTOR_EN_JJ:
        case ACTOR_EN_KZ:
            return true;
        default:
            return false;
    }
}

void BreakIfFlagSet(Actor* actor) {
    s32 params = (u16)actor->params;
    switch (actor->id) {
        case ACTOR_BG_BOMBWALL:
            if (((BgBombwall*)actor)->actionFunc == func_8086ED70 && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                ((BgBombwall*)actor)->collider.base.acFlags |= AC_HIT;
            }
            break;
        case ACTOR_BG_BREAKWALL:
            if (((BgBreakwall*)actor)->actionFunc == BgBreakwall_Wait && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                ((BgBreakwall*)actor)->collider.base.acFlags |= AC_HIT;
            }
            break;
        case ACTOR_BG_MIZU_BWALL:
            if (((BgMizuBwall*)actor)->actionFunc == BgMizuBwall_Idle &&
                Flags_GetSwitch(gPlayState, (params >> 8) & 0x3F)) {
                ((BgMizuBwall*)actor)->collider.base.acFlags |= AC_HIT;
            }
            break;
        case ACTOR_BG_HIDAN_HROCK: {
            BgHidanHrock* pillar = (BgHidanHrock*)actor;
            if (pillar->actionFunc == func_808896B8 && Flags_GetSwitch(gPlayState, pillar->unk_16A)) {
                pillar->collider.base.acFlags |= AC_HIT;
            }
            break;
        }
        case ACTOR_BG_HIDAN_HAMSTEP: {
            BgHidanHamstep* step = (BgHidanHamstep*)actor;
            if ((params & 0xFF) == 0 && step->action == 0 && Flags_GetSwitch(gPlayState, (params >> 8) & 0xFF)) {
                step->collider.base.acFlags |= AC_HIT;
            }
            break;
        }
        case ACTOR_BG_HIDAN_KOWARERUKABE:
            if (Flags_GetSwitch(gPlayState, (params >> 8) & 0x3F)) {
                BgHidanKowarerukabe_Break((BgHidanKowarerukabe*)actor, gPlayState);
                SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 40, NA_SE_EV_WALL_BROKEN);
                Actor_Kill(actor);
            }
            break;
        case ACTOR_DOOR_SHUTTER: {
            // A locked door another player unlocked (with their key, which already came off everyone's count)
            DoorShutter* door = (DoorShutter*)actor;
            if ((door->doorType == SHUTTER_KEY_LOCKED || door->doorType == SHUTTER_BOSS) && door->unlockTimer != 0 &&
                door->actionFunc == DoorShutter_Idle && door->unk_164 == 0 && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                door->unlockTimer = 0;
                Audio_PlayActorSound2(actor, door->doorType == SHUTTER_BOSS ? NA_SE_EV_CHAIN_KEY_UNLOCK_B
                                                                             : NA_SE_EV_CHAIN_KEY_UNLOCK);
            }
            break;
        }
        case ACTOR_EN_DOOR: {
            EnDoor* door = (EnDoor*)actor;
            if (door->lockTimer != 0 && door->playerIsOpening == 0 && door->actionFunc == EnDoor_Idle &&
                Flags_GetSwitch(gPlayState, params & 0x3F)) {
                door->lockTimer = 0;
                Audio_PlayActorSound2(actor, NA_SE_EV_CHAIN_KEY_UNLOCK);
            }
            break;
        }
        case ACTOR_BG_ICE_SHELTER: {
            // Red ice someone else melted with blue fire
            BgIceShelter* ice = (BgIceShelter*)actor;
            if (ice->actionFunc == BgIceShelter_Idle && !((params >> 6) & 1) && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                BgIceShelter_SetupMelt(ice);
                Audio_PlayActorSound2(actor, NA_SE_EV_ICE_MELT);
            }
            break;
        }
        case ACTOR_BG_HAKA_ZOU: {
            BgHakaZou* statue = (BgHakaZou*)actor;
            if (statue->actionFunc == BgHakaZou_WaitForHit && Flags_GetSwitch(gPlayState, statue->switchFlag)) {
                statue->collider.base.acFlags |= AC_HIT;
            }
            break;
        }
        case ACTOR_BG_JYA_BOMBIWA:
            if (Flags_GetSwitch(gPlayState, params & 0x3F)) {
                ((BgJyaBombiwa*)actor)->collider.base.acFlags |= AC_HIT;
            }
            break;
        case ACTOR_BG_JYA_BOMBCHUIWA: {
            BgJyaBombchuiwa* rock = (BgJyaBombchuiwa*)actor;
            if (rock->actionFunc == BgJyaBombchuiwa_WaitForExplosion && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                rock->collider.base.acFlags |= AC_HIT;
            }
            break;
        }
        case ACTOR_BG_JYA_MEGAMI: {
            // The Spirit Temple's statue face, cracked by another player's light
            BgJyaMegami* face = (BgJyaMegami*)actor;
            if (face->actionFunc == BgJyaMegami_DetectLight && Flags_GetSwitch(gPlayState, params & 0x3F)) {
                face->lightTimer = 41;
            }
            break;
        }
        case ACTOR_BG_YDAN_SP: {
            // The Deku Tree's floor web, broken or burned by another player
            BgYdanSp* web = (BgYdanSp*)actor;
            if (web->actionFunc == BgYdanSp_FloorWebIdle && Flags_GetSwitch(gPlayState, web->isDestroyedSwitchFlag)) {
                BgYdanSp_BurnWeb(web, gPlayState);
            }
            break;
        }
        case ACTOR_BG_DDAN_KD: {
            // Dodongo's Cavern's stairs, dropped by another player's bombs
            BgDdanKd* stairs = (BgDdanKd*)actor;
            if (stairs->actionFunc == BgDdanKd_CheckForExplosions && Flags_GetSwitch(gPlayState, params)) {
                stairs->actionFunc = BgDdanKd_LowerStairs;
            }
            break;
        }
        case ACTOR_EN_JJ: {
            // Jabu-Jabu, who another player fed: his mouth opens here too
            EnJj* jabu = (EnJj*)actor;
            if (actor->params == JABUJABU_MAIN && jabu->actionFunc == EnJj_WaitForFish &&
                Flags_GetEventChkInf(EVENTCHKINF_OFFERED_FISH_TO_JABU_JABU)) {
                jabu->actionFunc = EnJj_OpenMouth;
            }
            break;
        }
        case ACTOR_EN_KZ:
            // King Zora, who another player gave the letter to while this game wasn't watching
            if (Flags_GetEventChkInf(EVENTCHKINF_KING_ZORA_MOVED)) {
                EnKz_SyncMweep(actor, gPlayState, false);
            }
            break;
        case ACTOR_BG_DODOAGO: {
            // Dodongo's Cavern's big skull, whose mouth another player opened
            BgDodoago* skull = (BgDodoago*)actor;
            if ((skull->actionFunc == BgDodoago_WaitExplosives || skull->actionFunc == BgDodoago_LightOneEye) &&
                Flags_GetSwitch(gPlayState, params & 0x3F)) {
                skull->state = 0;
                skull->actionFunc = BgDodoago_OpenJaw;
            }
            break;
        }
        case ACTOR_BG_HIDAN_DALM: {
            // The hammer totem: knocked over the same way a hammer does it, minus the hit
            BgHidanDalm* totem = (BgHidanDalm*)actor;
            if (totem->actionFunc == BgHidanDalm_Wait && Flags_GetSwitch(gPlayState, totem->switchFlag)) {
                actor->world.rot.y += 0x4000;
                actor->world.pos.x += 32.5f * Math_SinS(actor->world.rot.y);
                actor->world.pos.z += 32.5f * Math_CosS(actor->world.rot.y);
                actor->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                actor->bgCheckFlags &= ~(2 | 8);
                actor->speedXZ = 10.0f;
                totem->actionFunc = BgHidanDalm_Shrink;
                Audio_PlayActorSound2(actor, NA_SE_EV_DARUMA_VANISH);
            }
            break;
        }
    }
}

// A sleeping Armos wakes when its own game's Link bumps into or hits it. In the game that runs it for everyone, another
// Link walking up to it (or hitting their copy, which comes in as damage) wakes it too.
void WakeArmosForOtherLinks(Actor* actor) {
    EnAm* armos = (EnAm*)actor;
    if (actor->params != ARMOS_ENEMY || armos->actionFunc != EnAm_Sleep || armos->unk_258 != 0) {
        return;
    }
    if (actor->colChkInfo.health < 8) {
        armos->unk_258 = 1;
        return;
    }
    for (Actor* npc = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; npc != nullptr; npc = npc->next) {
        if (npc->update != DummyPlayer_Update) {
            continue;
        }
        auto client = Anchor::Instance->clients.find(Anchor::Instance->GetDummyPlayerClientId(npc));
        if (client != Anchor::Instance->clients.end() && IsPeer(client->second) &&
            Actor_WorldDistXZToActor(actor, npc) < 70.0f && fabsf(actor->world.pos.y - npc->world.pos.y) < 80.0f) {
            armos->unk_258 = 1;
            return;
        }
    }
}

// Walk-up fire statues breathe at this game's Link by their own code. For another player's Link they breathe here
// too, so everyone sees the flames (they only burn the Link that set them off).
void BreatheAtOtherLinks(Actor* actor) {
    BgHidanSekizou* statue = (BgHidanSekizou*)actor;
    if (statue->updateFunc != func_8088D434) {
        return;
    }
    for (Actor* npc = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; npc != nullptr; npc = npc->next) {
        if (npc->update != DummyPlayer_Update) {
            continue;
        }
        auto client = Anchor::Instance->clients.find(Anchor::Instance->GetDummyPlayerClientId(npc));
        if (client == Anchor::Instance->clients.end() || !IsPeer(client->second) ||
            Actor_WorldDistXZToActor(actor, npc) >= 300.0f) {
            continue;
        }
        bool aligned[2] = { fabsf(actor->world.pos.x - npc->world.pos.x) < 80.0f,
                            fabsf(actor->world.pos.z - npc->world.pos.z) < 80.0f };
        s16 yaw = Actor_WorldYawTowardActor(actor, npc);
        for (s32 i = 0; i < 4; i++) {
            s16 diff = yaw - i * 0x4000;
            if (aligned[i % 2] && ABS(diff) <= 0x4000 && statue->unk_168[i] < 4) {
                statue->unk_168[i] = 35 - statue->unk_168[i];
            }
        }
    }
}

// MARK: - Bombs

// Other players' bombs, for show: a copy here follows theirs and blows up when theirs does. The copy hurts nobody and
// breaks nothing: what their bomb breaks or hits is sent on its own, and it hurts other players only through the
// room's PvP setting, on their own game.
struct OwnBomb {
    u16 id;
    Vec3f pos;
};
struct BombMirror {
    Actor* actor;
    u32 lastFrame;
};
std::unordered_map<Actor*, OwnBomb> sOwnBombs;
u16 sNextBombId = 1;
std::vector<nlohmann::json> sBombsEnded; // [id, x, y, z, exploded]
std::map<std::pair<uint32_t, u16>, BombMirror> sBombMirrors;
std::unordered_set<Actor*> sMirrorBombActors;

bool IsLiveBomb(Actor* actor) {
    return (actor->id == ACTOR_EN_BOM && actor->params == BOMB_BODY) ||
           (actor->id == ACTOR_EN_BOMBF && actor->params == BOMBFLOWER_BODY);
}

s16 BombTimer(Actor* actor) {
    return actor->id == ACTOR_EN_BOM ? ((EnBom*)actor)->timer : ((EnBombf*)actor)->timer;
}

void BombEnded(OwnBomb& bomb, bool exploded) {
    sBombsEnded.push_back({ bomb.id, bomb.pos.x, bomb.pos.y, bomb.pos.z, exploded });
}

void KillBombMirror(BombMirror& mirror, bool explode) {
    Actor* actor = mirror.actor;
    if (actor->update == nullptr) {
        return;
    }
    if (explode) {
        Vec3f pos = actor->world.pos;
        pos.y += 10.0f;
        Vec3f zero = { 0.0f, 0.0f, 0.0f };
        Vec3f rise = { 0.0f, 0.1f, 0.0f };
        EffectSsBomb2_SpawnLayered(gPlayState, &pos, &zero, &rise, 100, 19);
        SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &actor->world.pos, 40, NA_SE_IT_BOMB_EXPLOSION);
    }
    Actor_Kill(actor);
}

// Every frame: this game's lit bombs out, and other players' copies that stopped coming in taken away
void UpdateBombs() {
    if (gPlayState == nullptr || !IsEnabled() || !HasPeers()) {
        return;
    }
    nlohmann::json live = nlohmann::json::array();
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; actor != nullptr; actor = actor->next) {
        if (actor->update == nullptr || sMirrorBombActors.contains(actor)) {
            continue;
        }
        auto it = sOwnBombs.find(actor);
        if (IsLiveBomb(actor)) {
            if (it == sOwnBombs.end()) {
                it = sOwnBombs.emplace(actor, OwnBomb{ sNextBombId++, actor->world.pos }).first;
                if (sNextBombId == 0) {
                    sNextBombId = 1;
                }
            }
            it->second.pos = actor->world.pos;
            live.push_back({ it->second.id, actor->world.pos.x, actor->world.pos.y, actor->world.pos.z, BombTimer(actor) });
        } else if (it != sOwnBombs.end()) {
            // Blew up this frame
            BombEnded(it->second, true);
            sOwnBombs.erase(it);
        }
    }
    if (!live.empty() || !sBombsEnded.empty()) {
        nlohmann::json payload;
        payload["type"] = BOMBS;
        payload["live"] = live;
        payload["ended"] = sBombsEnded;
        SendToPeers(payload);
        sBombsEnded.clear();
    }
    for (auto it = sBombMirrors.begin(); it != sBombMirrors.end();) {
        if (it->second.actor->update == nullptr || sFrame - it->second.lastFrame > 20) {
            KillBombMirror(it->second, false);
            it = sBombMirrors.erase(it);
        } else {
            ++it;
        }
    }
}

void OnBombDestroy(Actor* actor) {
    sMirrorBombActors.erase(actor);
    auto it = sOwnBombs.find(actor);
    if (it != sOwnBombs.end()) {
        BombEnded(it->second, false);
        sOwnBombs.erase(it);
    }
}

// MARK: - Prop events

// Things a Link does to a prop that its own code can't see on another game: pulling a grave, playing the Song of Time
// at a block, cutting a sign. Sent as they happen; each game then does the same to its own copy.
std::unordered_set<Actor*> sPropRemote;                  // Doing what another player's did (so not sent back)
std::unordered_map<Actor*, s16> sTimeblockEffect;        // Song of Time blocks: their effect timer last frame
std::unordered_map<Actor*, u16> sSignParts;              // Signs: which parts were still on last frame
std::unordered_set<Actor*> sGravesPulled;

std::unordered_map<Actor*, Vec3f> sPushedPos;           // Pushable statues: where they were last frame
std::unordered_map<Actor*, u32> sPushedHereUntil;        // ...and until when this game's Link was pushing

// Props a Link moves by pushing, pulling or riding them: the Fire Temple's big statue, the Gerudo Training Ground's
// spinning floor, the Spirit Temple's sun mirrors, the Forest Temple's spinning walls, the Ice Cavern's and Ganon's
// Castle's ice blocks, crates. Whoever is moving one sends where it is, and everyone else puts theirs there.
bool IsPushableStatue(Actor* actor) {
    switch (actor->id) {
        case ACTOR_BG_HIDAN_ROCK:
            return ((BgHidanRock*)actor)->type == 0;
        case ACTOR_EN_AM:
            return actor->params == ARMOS_STATUE;
        case ACTOR_BG_MENKURI_KAITEN:
        case ACTOR_BG_JYA_COBRA:
        case ACTOR_BG_MORI_KAITENKABE:
        case ACTOR_BG_ICE_OBJECTS:
        case ACTOR_BG_GND_ICEBLOCK:
        case ACTOR_BG_PUSHBOX:
            return true;
        default:
            return false;
    }
}

bool IsMovedHere(Actor* actor) {
    Player* player = GET_PLAYER(gPlayState);
    if (actor->id == ACTOR_BG_MENKURI_KAITEN) {
        return DynaPolyActor_IsPlayerAbove((DynaPolyActor*)actor);
    }
    return (player->stateFlags2 & PLAYER_STATE2_MOVING_DYNAPOLY) && player->actor.wallBgId != BGCHECK_SCENE &&
           (Actor*)DynaPoly_GetActor(&gPlayState->colCtx, player->actor.wallBgId) == actor;
}

std::unordered_map<Actor*, s16> sMovedRot;               // Their facing last frame
std::unordered_map<Actor*, s16> sEyeTimer;               // Training Ground eyes: their timer last frame
std::unordered_map<Actor*, void*> sKingZoraAction;      // King Zora: what he was doing last frame
std::unordered_map<Actor*, void*> sSkullAction;          // Dodongo's skull: what it was doing last frame

bool IsPropEventActor(Actor* actor) {
    return actor->id == ACTOR_BG_HAKA || actor->id == ACTOR_OBJ_TIMEBLOCK ||
           (actor->id == ACTOR_EN_KANBAN && actor->params != ENKANBAN_PIECE) || IsPushableStatue(actor) ||
           actor->id == ACTOR_BG_MENKURI_EYE || actor->id == ACTOR_BG_DODOAGO || actor->id == ACTOR_EN_KZ;
}

void SendPropEvent(Key key, const char* kind, nlohmann::json data) {
    nlohmann::json payload;
    payload["type"] = PROP_EVENT;
    payload["key"] = key;
    payload["kind"] = kind;
    payload["data"] = data;
    SendToPeers(payload);
}

void PropEventPostUpdate(Actor* actor, Key key) {
    if (IsPushableStatue(actor)) {
        if (IsMovedHere(actor)) {
            sPushedHereUntil[actor] = sFrame + 10;
        }
        auto last = sPushedPos.find(actor);
        auto lastRot = sMovedRot.find(actor);
        auto until = sPushedHereUntil.find(actor);
        bool moved = last == sPushedPos.end() || last->second.x != actor->world.pos.x ||
                     last->second.y != actor->world.pos.y || last->second.z != actor->world.pos.z ||
                     lastRot == sMovedRot.end() || lastRot->second != actor->shape.rot.y;
        if (moved && until != sPushedHereUntil.end() && until->second >= sFrame) {
            SendPropEvent(key, "moved",
                          { { "pos", { actor->world.pos.x, actor->world.pos.y, actor->world.pos.z } },
                            { "home", { actor->home.pos.x, actor->home.pos.y, actor->home.pos.z } },
                            { "rot", { actor->shape.rot.y, actor->world.rot.y } } });
        }
        sPushedPos[actor] = actor->world.pos;
        sMovedRot[actor] = actor->shape.rot.y;
        return;
    }
    switch (actor->id) {
        case ACTOR_BG_HAKA:
            if (((BgHaka*)actor)->actionFunc == BgHaka_Pull && sGravesPulled.insert(actor).second &&
                !sPropRemote.erase(actor)) {
                SendPropEvent(key, "pull", nullptr);
            }
            break;
        case ACTOR_OBJ_TIMEBLOCK: {
            ObjTimeblock* block = (ObjTimeblock*)actor;
            auto it = sTimeblockEffect.find(actor);
            // The song just went off here: its effect timer starts over
            if (it != sTimeblockEffect.end() && block->demoEffectTimer > it->second && !sPropRemote.erase(actor)) {
                s32 flag = actor->params & 0x3F;
                SendPropEvent(key, "song",
                              { { "flag", Flags_GetSwitch(gPlayState, flag) ? 1 : 0 }, { "alt", (actor->params >> 15) & 1 } });
            }
            sTimeblockEffect[actor] = block->demoEffectTimer;
            break;
        }
        case ACTOR_BG_DODOAGO: {
            // An eye of Dodongo's skull this game's bomb just lit: everyone's lights it, so two players can light one
            // each
            BgDodoago* skull = (BgDodoago*)actor;
            auto last = sSkullAction.find(actor);
            if (last != sSkullAction.end() && last->second == (void*)BgDodoago_WaitExplosives &&
                skull->actionFunc == BgDodoago_LightOneEye && !sPropRemote.erase(actor)) {
                SendPropEvent(key, "skulleye", { { "eye", skull->state } });
            }
            sSkullAction[actor] = (void*)skull->actionFunc;
            break;
        }
        case ACTOR_EN_KZ: {
            // King Zora starts moving aside for this game's letter: he does for everyone in the room
            EnKz* king = (EnKz*)actor;
            auto last = sKingZoraAction.find(actor);
            if (last != sKingZoraAction.end() && last->second == (void*)EnKz_PreMweepWait &&
                king->actionFunc == EnKz_SetupMweep && !sPropRemote.erase(actor)) {
                SendPropEvent(key, "mweep", nullptr);
            }
            sKingZoraAction[actor] = (void*)king->actionFunc;
            break;
        }
        case ACTOR_BG_MENKURI_EYE: {
            // A Gerudo Training Ground eye this game's Link just shot: its timer starts over
            s16 timer = ((BgMenkuriEye*)actor)->framesUntilDisable;
            auto last = sEyeTimer.find(actor);
            if (last != sEyeTimer.end() && timer > last->second && !sPropRemote.erase(actor)) {
                SendPropEvent(key, "eye", nullptr);
            }
            sEyeTimer[actor] = timer;
            break;
        }
        case ACTOR_EN_KANBAN: {
            EnKanban* sign = (EnKanban*)actor;
            auto it = sSignParts.find(actor);
            // A cut takes parts off (they all come back when everyone's far away, on each game by itself)
            if (it != sSignParts.end() && (sign->partFlags & ~it->second) == 0 && sign->partFlags != it->second &&
                !sPropRemote.erase(actor)) {
                SendPropEvent(key, "cut", { { "cut", sign->cutType } });
            }
            sSignParts[actor] = sign->partFlags;
            break;
        }
    }
}


// MARK: - Cutscenes
// A scripted cutscene one player starts pulls in everyone else in that room: each game plays the same script. The
// scripts live in the game's executable (resource paths, or arrays in the actors' code), so they go by their offset
// in it, which is the same in everyone's copy of this build. Where the script would end by taking the player
// somewhere, it just ends for the others (Cutscene_Command_Terminator).

const u16 CS_INDEX_SCRIPTED = 0xFFFD;
void* sCsLastSegment = nullptr;       // The script this game is playing, once it's been seen
void* sCsRemoteSegment = nullptr;     // Another player's script this game was told to start
uint32_t sCsRemotePendingUntil = 0;   // ...which starts once nothing else is going on, or not at all
s16 sCoopScene = -1;

// Ones that are about the player who set them off, not the place: blue warps, owl flights, horse jumps
bool IsPersonalCutscene(const void* segment) {
    static const void* const warps[] = { gChildWarpInCS,  gChildWarpInToTCS, gChildWarpOutCS, gChildWarpOutToTCS,
                                         gAdultWarpInCS,  gAdultWarpInToTCS, gAdultWarpOutCS, gAdultWarpOutToTCS };
    for (const void* warp : warps) {
        if (segment == warp) {
            return true;
        }
    }
    if (ResourceMgr_OTRSigCheck((char*)segment)) {
        const char* path = (const char*)segment;
        return strstr(path, "OwlCs") != nullptr || strstr(path, "BridgeJump") != nullptr;
    }
    return false;
}

// The first bytes of a script, to be sure an offset means the same thing in both games
std::string ScriptCheck(const void* segment) {
    static const char* hex = "0123456789abcdef";
    std::string out;
    for (int i = 0; i < 16; i++) {
        u8 byte = ((const u8*)segment)[i];
        out += hex[byte >> 4];
        out += hex[byte & 0xF];
    }
    return out;
}

// This game's Link could be pulled into a cutscene right now
bool IsFreeForCutscene() {
    Player* player = GET_PLAYER(gPlayState);
    return gPlayState->csCtx.state == CS_STATE_IDLE && gSaveContext.cutsceneTrigger == 0 &&
           gPlayState->transitionTrigger == TRANS_TRIGGER_OFF && gPlayState->transitionMode == TRANS_MODE_OFF &&
           gPlayState->msgCtx.msgMode == MSGMODE_NONE && gPlayState->pauseCtx.state == 0 &&
           gSaveContext.gameMode == GAMEMODE_NORMAL && gSaveContext.health > 0 && !Player_InCsMode(gPlayState) &&
           player->rideActor == nullptr;
}

void SendCutscene(void* segment) {
    uint64_t offset;
    if (!AnchorImage::ToOffset(segment, &offset) || IsPersonalCutscene(segment)) {
        return;
    }
    nlohmann::json payload;
    payload["type"] = CUTSCENE;
    payload["offset"] = offset;
    payload["check"] = ScriptCheck(segment);
    payload["room"] = gPlayState->roomCtx.curRoom.num;
    payload["age"] = gSaveContext.linkAge;
    SendToPeers(payload);
}

bool sRutoDriving = false;

void OnCoopSceneChange() {
    sCsLastSegment = nullptr;
    sCsRemoteSegment = nullptr;
    sCsRemotePendingUntil = 0;
    gCoopRemoteCutscene = 0;
    sRutoDriving = false;
}

void WatchCutscene() {
    if (gPlayState->sceneNum != sCoopScene) {
        sCoopScene = gPlayState->sceneNum;
        OnCoopSceneChange();
    }
    CutsceneContext& cs = gPlayState->csCtx;
    if (cs.state == CS_STATE_IDLE) {
        sCsLastSegment = nullptr;
        if (gCoopRemoteCutscene && sFrame > sCsRemotePendingUntil) {
            // Over, or it never got to start here
            if (gSaveContext.cutsceneTrigger == 1 && cs.segment == sCsRemoteSegment) {
                gSaveContext.cutsceneTrigger = 0;
            }
            gCoopRemoteCutscene = 0;
            sCsRemoteSegment = nullptr;
        }
        return;
    }
    if (cs.segment == sCsLastSegment) {
        return;
    }
    sCsLastSegment = cs.segment;
    // Started in this game, mid-scene (not on the way in)
    if (!gCoopRemoteCutscene && gSaveContext.cutsceneIndex == CS_INDEX_SCRIPTED && gPlayState->gameplayFrames > 40 &&
        HasPeers()) {
        SendCutscene(cs.segment);
    }
}

// MARK: - Princess Ruto
// Whoever carries Ruto in Jabu-Jabu sends where she is until she's sitting somewhere again. Everyone else's Ruto shows
// that in the meantime, and can't be picked up.

const int RUTO_FIRST_RESTING = 22; // Waiting to talk, talking, or sitting waiting to be picked up
const int RUTO_LAST_RESTING = 27;
s32 sRutoRestFrames = 0;
uint32_t sRutoMirrorUntil = 0;

Actor* FindRuto() {
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; actor != nullptr; actor = actor->next) {
        if (actor->id == ACTOR_EN_RU1 && actor->update != nullptr) {
            return actor;
        }
    }
    return nullptr;
}

bool IsHeldHere(Actor* actor) {
    Player* player = GET_PLAYER(gPlayState);
    return actor->parent == &player->actor || player->heldActor == actor;
}

void SendRuto(EnRu1* ruto, bool carry, bool gone = false) {
    Actor* actor = &ruto->actor;
    nlohmann::json payload;
    payload["type"] = RUTO;
    payload["carry"] = carry;
    payload["gone"] = gone;
    payload["pos"] = { actor->world.pos.x, actor->world.pos.y, actor->world.pos.z };
    payload["rot"] = actor->shape.rot.y;
    payload["action"] = ruto->action;
    if (carry) {
        payload["draw"] = ruto->drawConfig;
        payload["alpha"] = ruto->alpha;
        if (IsAnimPath(ruto->skelAnime.animation)) {
            NoteOwnAnim(ruto->skelAnime.animation);
            payload["anim"] = (const char*)ruto->skelAnime.animation;
        }
        payload["frame"] = ruto->skelAnime.curFrame;
    } else {
        payload["home"] = { actor->home.pos.x, actor->home.pos.y, actor->home.pos.z };
        payload["rooms"] = { ruto->roomNum2, ruto->roomNum3 };
    }
    SendToPeers(payload);
}

void RutoPostUpdate(EnRu1* ruto) {
    bool held = IsHeldHere(&ruto->actor);
    if (held && !sRutoDriving) {
        sRutoDriving = true;
        sRutoMirrorUntil = 0;
        sRutoRestFrames = 0;
    }
    if (!sRutoDriving) {
        return;
    }
    bool resting = !held && ruto->action >= RUTO_FIRST_RESTING && ruto->action <= RUTO_LAST_RESTING;
    sRutoRestFrames = resting ? sRutoRestFrames + 1 : 0;
    if (sRutoRestFrames >= 3) {
        SendRuto(ruto, false);
        sRutoDriving = false;
    } else if (sFrame % 2 == 0) {
        SendRuto(ruto, true);
    }
}

void RutoPreUpdate(EnRu1* ruto, bool* should) {
    if (sRutoDriving || sFrame >= sRutoMirrorUntil || IsHeldHere(&ruto->actor)) {
        return;
    }
    // Someone else has her: she only animates here
    *should = false;
    SkelAnime_Update(&ruto->skelAnime);
    EnRu1_UpdateEyes(ruto);
}

void OnRutoDestroy(EnRu1* ruto) {
    if (sRutoDriving && IsEnabled() && HasPeers()) {
        SendRuto(ruto, false, true);
    }
    sRutoDriving = false;
}

void ReadVec(const nlohmann::json& value, Vec3f* out) {
    if (value.is_array() && value.size() == 3 && value[0].is_number() && value[1].is_number() &&
        value[2].is_number()) {
        *out = { value[0].get<f32>(), value[1].get<f32>(), value[2].get<f32>() };
    }
}

} // namespace

void KeepActorsNearPeersAwake() {
    KeepActorsNearPeersAwakeHere();
    UpdateBombs();
}

// MARK: - Hooks

void Reset() {
    sScene = -1;
    sRoom = -1;
    sRemote.clear();
    sSent.clear();
    sLastHealth.clear();
    sHealthSentFrame.clear();
    sDead.clear();
    sKilledHere.clear();
    sRemoteZero.clear();
    sBlocks.clear();
    sSynced.clear();
    sDerivedKeys.clear();
    sSpawnOwner.clear();
    sOwnBombs.clear();
    sBombsEnded.clear();
    sBombMirrors.clear();
    sBreakableKeys.clear();
    sBreakableWasCut.clear();
    sGone.clear();
    sTakenHere.clear();
    sSeenActors.clear();
}

// MARK: - Ganondorf's light ball

/**
 * One light ball for everyone. The room owner's game runs it; it goes for the Link nearest to Ganondorf when he throws
 * it, and for whoever hit it back last when he returns it. Everyone else's ball follows the owner's. A player who hits
 * it back on their own screen tells the owner (LIGHT_BALL_RETURN), and a ball that reaches a player shocks them in
 * their own game. Only the owner's ball can hit Ganondorf, which reaches everyone through his own state.
 */
static const std::string LIGHT_BALL = "LIGHT_BALL";
static const std::string LIGHT_BALL_RETURN = "LIGHT_BALL_RETURN";

namespace {
constexpr uint32_t LIGHT_BALL_TIMEOUT = 15; // Frames without the owner's ball before ours fades out
constexpr uint32_t RETURN_GRACE = 10;       // Frames our own return stands before the owner has heard about it
constexpr u8 RETURN_SWORD = 1;
constexpr u8 RETURN_DESTROYED = 2; // What makes it burst instead (dmgFlags 0x100000)
constexpr u8 RETURN_BOTTLE = 3;

struct OwnerLightBall {
    uint32_t frame = 0;
    Vec3f pos = {};
    s16 rotX = 0;
    s16 rotY = 0;
    f32 speed = 0;
    s16 state = 0;
    s16 volleys = 0;
    s16 timer1 = 0;
    bool fading = false;
    uint32_t target = 0;
};

OwnerLightBall sOwnerBall;
bool sHaveOwnerBall = false;
Actor* sMirrorBall = nullptr;   // This game's copy of the owner's ball
bool sMirrorFollowed = false;   // ...has had the owner's state at least once
uint32_t sReturnSentFrame = 0;  // When this game's Link hit it back
bool sShockedHere = false;      // This flight has already shocked this game's Link
uint32_t sBallTarget = 0;       // Owner: who the ball is going for
s16 sBallLastState = -1;        // Owner: the ball's state last frame
} // namespace

bool IsGanonLightBall(Actor* actor) {
    return actor->id == ACTOR_BOSS_GANON && actor->params >= 0x64 && actor->params < 0xC8;
}

Actor* FindPuppet(uint32_t clientId) {
    for (Actor* npc = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; npc != nullptr; npc = npc->next) {
        if (npc->update == DummyPlayer_Update && Anchor::Instance->GetDummyPlayerClientId(npc) == clientId) {
            return npc;
        }
    }
    return nullptr;
}

// This game's Link, or the puppet of the player with that client ID
Actor* LinkOf(uint32_t clientId) {
    if (clientId == Anchor::Instance->ownClientId) {
        return &GET_PLAYER(gPlayState)->actor;
    }
    return FindPuppet(clientId);
}

uint32_t NearestLinkTo(Vec3f* pos) {
    uint32_t nearest = Anchor::Instance->ownClientId;
    f32 nearestDistSq = Math3D_Vec3fDistSq(pos, &GET_PLAYER(gPlayState)->actor.world.pos);
    for (auto& [clientId, client] : Anchor::Instance->clients) {
        Actor* puppet = IsPeer(client) ? FindPuppet(clientId) : nullptr;
        if (puppet != nullptr && Math3D_Vec3fDistSq(pos, &puppet->world.pos) < nearestDistSq) {
            nearestDistSq = Math3D_Vec3fDistSq(pos, &puppet->world.pos);
            nearest = clientId;
        }
    }
    return nearest;
}

void AimLightBall(BossGanon* ball, Vec3f* at, f32 yOffset) {
    f32 dx = at->x - ball->actor.world.pos.x;
    f32 dy = (at->y + yOffset) - ball->actor.world.pos.y;
    f32 dz = at->z - ball->actor.world.pos.z;
    ball->actor.world.rot.y = Math_Atan2S(dz, dx);
    ball->actor.world.rot.x = Math_Atan2S(sqrtf(SQ(dx) + SQ(dz)), dy);
}

// What the ball does when it reaches Link, minus the shock (that's for the game whose Link it is)
void EndLightBallAtLink(BossGanon* ball) {
    BossGanon* gdf = (BossGanon*)ball->actor.parent;
    ball->unk_1A8 = 1;
    SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &ball->actor.world.pos, 80, NA_SE_EN_GANON_HIT_THUNDER);
    if (gdf != nullptr && gdf->actionFunc == BossGanon_PlayTennis) {
        BossGanon_SetupWait(gdf, gPlayState);
        gdf->timers[0] = 125;
    }
}

void SendLightBall(BossGanon* ball) {
    nlohmann::json payload;
    payload["type"] = LIGHT_BALL;
    payload["room"] = ball->actor.room;
    payload["pos"] = { ball->actor.world.pos.x, ball->actor.world.pos.y, ball->actor.world.pos.z };
    payload["rot"] = { ball->actor.world.rot.x, ball->actor.world.rot.y };
    payload["speed"] = ball->actor.speedXZ;
    payload["state"] = ball->unk_1C2;
    payload["volleys"] = ball->unk_1A4;
    payload["timer1"] = ball->timers[1];
    payload["fading"] = ball->unk_1A8 != 0;
    payload["target"] = sBallTarget;
    SendToPeers(payload);
}

// The room owner's ball, after its own update
void LightBallOwnerPostUpdate(BossGanon* ball) {
    BossGanon* gdf = (BossGanon*)ball->actor.parent;
    uint32_t self = Anchor::Instance->ownClientId;
    if (ball->unk_1A8 == 0 && gdf != nullptr) {
        bool thrown = ball->unk_1A2 == 1;
        bool volleyed = sBallLastState == 2 && ball->unk_1C2 == 0;
        if (thrown) {
            sBallTarget = NearestLinkTo(&gdf->actor.world.pos);
        } else if (sBallLastState == 0 && (ball->unk_1C2 == 1 || ball->unk_1C2 == 3)) {
            sBallTarget = self; // This game's Link hit it back
        }
        Actor* target = LinkOf(sBallTarget);
        if (target == nullptr) {
            sBallTarget = self;
            target = LinkOf(self);
        }
        if ((thrown || volleyed) && sBallTarget != self) {
            AimLightBall(ball, &target->world.pos, thrown ? 30.0f : 40.0f);
        }
        if (ball->unk_1C2 == 0 && sBallTarget != self) {
            Vec3f at = target->world.pos;
            at.y += 40.0f;
            if (Math_Vec3f_DistXYZ(&ball->actor.world.pos, &at) <= 25.0f) {
                EndLightBallAtLink(ball);
            }
        }
    }
    sBallLastState = ball->unk_1C2;
    SendLightBall(ball);
}

void SendLightBallReturn(u8 kind, bool spin) {
    nlohmann::json payload;
    payload["type"] = LIGHT_BALL_RETURN;
    payload["kind"] = kind;
    payload["spin"] = spin;
    SendToPeers(payload);
}

// Everyone else's ball: the owner's position and state, this game's Link hitting it back or being shocked by it
void LightBallFollowerPreUpdate(BossGanon* ball, bool* should) {
    if (ball->unk_1A8 != 0) {
        return; // Fading out by itself: only effects
    }
    for (Actor* other = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; other != nullptr; other = other->next) {
        if (other != &ball->actor && IsGanonLightBall(other) && other->update != nullptr &&
            ((BossGanon*)other)->unk_1A8 == 0 && other == sMirrorBall) {
            Actor_Kill(&ball->actor); // One copy is enough
            *should = false;
            return;
        }
    }
    if (sMirrorBall != &ball->actor) {
        sMirrorBall = &ball->actor;
        sMirrorFollowed = false;
        sShockedHere = false;
    }
    *should = false;
    bool fresh = sHaveOwnerBall && sFrame - sOwnerBall.frame <= LIGHT_BALL_TIMEOUT;
    if (!fresh) {
        if (sMirrorFollowed) {
            ball->unk_1A8 = 1; // The owner's is gone
        }
        return; // Not thrown on the owner's game yet
    }

    uint32_t self = Anchor::Instance->ownClientId;
    bool returning = sReturnSentFrame != 0 && sFrame - sReturnSentFrame < RETURN_GRACE && sOwnerBall.state == 0;
    if (!returning) {
        ball->actor.world.pos = sOwnerBall.pos;
        ball->actor.world.rot.x = sOwnerBall.rotX;
        ball->actor.world.rot.y = sOwnerBall.rotY;
        ball->actor.speedXZ = sOwnerBall.speed;
        ball->unk_1C2 = sOwnerBall.state;
        ball->unk_1A4 = sOwnerBall.volleys;
        ball->timers[1] = sOwnerBall.timer1;
        sMirrorFollowed = true;
        if (sOwnerBall.state != 0) {
            sShockedHere = false;
            sReturnSentFrame = 0;
        }
        if (sOwnerBall.fading) {
            ball->unk_1A8 = 1;
            return;
        }
    }

    ball->unk_1A2++;
    Actor_UpdateVelocityXYZ(&ball->actor);
    Actor_UpdatePos(&ball->actor);
    Actor_SetScale(&ball->actor, (ball->unk_1A2 % 2) != 0 ? 6.0f : 5.25f);
    ball->actor.shape.rot.z += (s16)(Rand_ZeroOne() * 20000.0f) + 0x4000;
    Audio_PlayActorSound2(&ball->actor, NA_SE_EN_GANON_FIRE - SFX_FLAG);
    if (ball->timers[1] != 0) {
        ball->timers[1]--;
    }

    Player* player = GET_PLAYER(gPlayState);
    BossGanon* gdf = (BossGanon*)ball->actor.parent;
    if (ball->unk_1C2 == 0 && !returning && gdf != nullptr) {
        Vec3f linkAt = player->actor.world.pos;
        linkAt.y += 40.0f;
        f32 linkDist = Math_Vec3f_DistXYZ(&ball->actor.world.pos, &linkAt);
        bool bottle = (player->stateFlags1 & PLAYER_STATE1_SWINGING_BOTTLE) &&
                      ABS((s16)(player->actor.shape.rot.y -
                                Math_Vec3f_Yaw(&player->actor.world.pos, &gdf->actor.world.pos))) < 0x2000 &&
                      linkDist <= 25.0f;
        if ((ball->collider.base.acFlags & AC_HIT) || bottle) {
            ball->collider.base.acFlags &= ~AC_HIT;
            ColliderInfo* hitBy = ball->collider.info.acHitInfo;
            u8 kind = bottle ? RETURN_BOTTLE
                             : (hitBy != nullptr && (hitBy->toucher.dmgFlags & 0x100000)) ? RETURN_DESTROYED
                                                                                         : RETURN_SWORD;
            SendLightBallReturn(kind, player->meleeWeaponAnimation >= 0x18);
            sReturnSentFrame = sFrame;
            if (kind != RETURN_DESTROYED) {
                // Off back toward him until the owner's state catches up
                AimLightBall(ball, &gdf->unk_1FC, 0.0f);
                ball->unk_1C2 = 1;
                ball->timers[1] = 2;
                Audio_PlaySfxGeneral(NA_SE_IT_SWORD_REFLECT_MG, &player->actor.projectedPos, 4,
                                     &gSfxDefaultFreqAndVolScale, &gSfxDefaultFreqAndVolScale, &gSfxDefaultReverb);
            }
        } else if (sOwnerBall.target == self && linkDist <= 25.0f && !sShockedHere) {
            sShockedHere = true;
            Actor_SetPlayerKnockbackLarge(gPlayState, &ball->actor, 3.0f, ball->actor.world.rot.y, 0.0f, 0x30);
            SoundSource_PlaySfxAtFixedWorldPos(gPlayState, &ball->actor.world.pos, 40, NA_SE_EN_GANON_HIT_THUNDER);
        }
    }

    Collider_UpdateCylinder(&ball->actor, &ball->collider);
    if (ball->timers[1] == 0) {
        CollisionCheck_SetAC(gPlayState, &gPlayState->colChkCtx, &ball->collider.base);
    }
}

void HandlePacket_LightBall(nlohmann::json& payload) {
    if (!IsForThisScene(payload) || !payload.contains("clientId")) {
        return;
    }
    s8 room = payload["room"].get<s8>();
    if (payload["clientId"].get<uint32_t>() != RoomOwner(room) || OwnsRoom(room)) {
        return;
    }
    sOwnerBall.frame = sFrame;
    sOwnerBall.pos = { payload["pos"][0].get<f32>(), payload["pos"][1].get<f32>(), payload["pos"][2].get<f32>() };
    sOwnerBall.rotX = payload["rot"][0].get<s16>();
    sOwnerBall.rotY = payload["rot"][1].get<s16>();
    sOwnerBall.speed = payload["speed"].get<f32>();
    sOwnerBall.state = payload["state"].get<s16>();
    sOwnerBall.volleys = payload["volleys"].get<s16>();
    sOwnerBall.timer1 = payload["timer1"].get<s16>();
    sOwnerBall.fading = payload["fading"].get<bool>();
    sOwnerBall.target = payload["target"].get<uint32_t>();
    sHaveOwnerBall = true;

    // Thrown on the owner's game but not on ours (we came in late, or ours already faded)
    if (sOwnerBall.fading) {
        return;
    }
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (IsGanonLightBall(actor) && actor->update != nullptr && ((BossGanon*)actor)->unk_1A8 == 0) {
            return;
        }
    }
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (actor->id == ACTOR_BOSS_GANON && actor->params < 0x64 && actor->params != 1 && actor->update != nullptr) {
            Actor_SpawnAsChild(&gPlayState->actorCtx, actor, gPlayState, ACTOR_BOSS_GANON, sOwnerBall.pos.x,
                               sOwnerBall.pos.y, sOwnerBall.pos.z, 0, 0, 0, 0x64);
            return;
        }
    }
}

// Someone else hit the room owner's ball back on their screen: what the ball does when this game's Link does it
void HandlePacket_LightBallReturn(nlohmann::json& payload) {
    if (!IsForThisScene(payload) || !payload.contains("clientId")) {
        return;
    }
    BossGanon* ball = nullptr;
    for (Actor* actor = gPlayState->actorCtx.actorLists[ACTORCAT_BOSS].head; actor != nullptr; actor = actor->next) {
        if (IsGanonLightBall(actor) && actor->update != nullptr && ((BossGanon*)actor)->unk_1A8 == 0) {
            ball = (BossGanon*)actor;
        }
    }
    if (ball == nullptr || ball->unk_1C2 != 0 || !OwnsRoom(ball->actor.room) || ball->actor.parent == nullptr) {
        return;
    }
    BossGanon* gdf = (BossGanon*)ball->actor.parent;
    uint32_t sender = payload["clientId"].get<uint32_t>();
    u8 kind = payload.value("kind", RETURN_SWORD);
    if (kind == RETURN_DESTROYED) {
        ball->unk_1A8 = 1;
        if (gdf->actionFunc == BossGanon_PlayTennis) {
            BossGanon_SetupWait(gdf, gPlayState);
        }
        return;
    }
    AimLightBall(ball, &gdf->unk_1FC, 0.0f);
    ball->unk_1A4++;
    ball->timers[1] = 2;
    Audio_PlayActorSound2(&ball->actor, NA_SE_IT_SWORD_REFLECT_MG);
    if (kind == RETURN_BOTTLE) {
        ball->unk_1C2 = Rand_ZeroOne() < 0.9f ? 1 : 3;
    } else {
        Actor* returner = FindPuppet(sender);
        f32 distSq = returner != nullptr ? Math3D_Vec3fDistSq(&gdf->actor.world.pos, &returner->world.pos) : 0.0f;
        // From 250 units away it takes at least 3 volleys
        if (distSq > 62500.0f && ball->unk_1A4 < 3) {
            ball->unk_1C2 = 1;
        } else {
            ball->unk_1C2 = Rand_ZeroOne() < 0.7f ? 1 : 3;
        }
        if (payload.value("spin", false)) {
            ball->actor.speedXZ = 20.0f;
        }
    }
    sBallTarget = sender;
    sBallLastState = ball->unk_1C2;
}

void CheckNewActor(Actor* actor, Key key);

void OnShouldActorUpdate(Actor* actor, bool* should) {
    if (actor->id == ACTOR_EN_RU1) {
        if (IsEnabled() && HasPeers()) {
            RutoPreUpdate((EnRu1*)actor, should);
        }
        return;
    }
    if (IsFlagBreakable(actor)) {
        if (IsEnabled()) {
            BreakIfFlagSet(actor);
        }
        return;
    }
    if (actor->category == ACTORCAT_EXPLOSIVE && sMirrorBombActors.contains(actor)) {
        *should = false;
        return;
    }
    if (IsGanonLightBall(actor)) {
        if (IsEnabled() && HasPeers() && !OwnsRoom(actor->room)) {
            LightBallFollowerPreUpdate((BossGanon*)actor, should);
        }
        return;
    }
    const StateSyncDef* def = FindDef(actor);
    bool isEnemy = def == nullptr && IsSyncedEnemy(actor);
    if ((!isEnemy && def == nullptr && actor->id != ACTOR_OBJ_OSHIHIKI && !IsBreakable(actor)) || !IsEnabled()) {
        return;
    }
    CheckScene();
    DeriveKey(actor);
    Key key;
    if (!HasPeers()) {
        return;
    }
    if (IsBreakable(actor)) {
        if (GetKey(actor, &key)) {
            CheckNewActor(actor, key);
            BreakablePreUpdate(actor, key, should);
        }
    } else if (def != nullptr) {
        if (!def->targetsOwnLink && !def->npc) {
            TargetNearestLink(actor);
        }
        if (!def->isMember && GetKey(actor, &key)) {
            CheckNewActor(actor, key);
            SyncedPreUpdate(actor, key, *def);
        }
    } else if (GetKey(actor, &key)) {
        CheckNewActor(actor, key);
        if (isEnemy) {
            EnemyPreUpdate(actor, key, should);
        } else {
            BlockPreUpdate(actor, key);
        }
    }
}

void OnActorUpdate(Actor* actor) {
    if (actor->id == ACTOR_EN_RU1) {
        if (IsEnabled() && HasPeers()) {
            RutoPostUpdate((EnRu1*)actor);
        }
        return;
    }
    if (actor->id == ACTOR_BG_HIDAN_SEKIZOU) {
        if (IsEnabled() && HasPeers()) {
            BreatheAtOtherLinks(actor);
        }
    }
    if (actor->id == ACTOR_EN_AM) {
        Key key;
        if (IsEnabled() && HasPeers() && GetKey(actor, &key) && OwnsActor(actor, key)) {
            WakeArmosForOtherLinks(actor);
        }
    }
    if (IsPropEventActor(actor)) {
        Key key;
        if (IsEnabled() && HasPeers() && GetKey(actor, &key)) {
            PropEventPostUpdate(actor, key);
        }
        return;
    }
    if (IsGanonLightBall(actor)) {
        if (IsEnabled() && HasPeers() && OwnsRoom(actor->room)) {
            LightBallOwnerPostUpdate((BossGanon*)actor);
        }
        return;
    }
    if (IsBreakable(actor)) {
        if (IsEnabled() && HasPeers()) {
            BreakablePostUpdate(actor);
        }
        return;
    }
    bool isEnemy = IsSyncedEnemy(actor);
    if ((!isEnemy && actor->id != ACTOR_OBJ_OSHIHIKI) || !IsEnabled()) {
        return;
    }
    Key key;
    if (!HasPeers() || !GetKey(actor, &key)) {
        return;
    }
    if (isEnemy) {
        EnemyPostUpdate(actor, key);
    } else {
        BlockPostUpdate(actor, key);
    }
}

void OnEnemyDefeat(Actor* actor) {
    Key key;
    if (!IsEnabled() || !IsSyncedEnemy(actor) || !GetKey(actor, &key)) {
        return;
    }
    CheckScene();
    sKilledHere.insert(key);
    if (!sDead.insert(key).second || !HasPeers()) {
        return;
    }
    nlohmann::json payload;
    payload["type"] = ACTOR_KILL;
    payload["actors"] = nlohmann::json::array({ key });
    payload["effect"] = true;
    SendToPeers(payload);
}

// A room that loads again spawns new copies of its actors
// What's known about the actor that had this key before (a room that loads again spawns new copies of its actors)
void ForgetKey(Key key) {
    sRemote.erase(key);
    sRemoteZero.erase(key);
    sKilledHere.erase(key);
    sLastHealth.erase(key);
    sSent.erase(key);
    sBlocks.erase(key);
    auto synced = sSynced.find(key);
    if (synced != sSynced.end()) {
        // Still defeated while anyone is in its room, like enemies stay dead
        bool defeated = synced->second.defeated;
        synced->second = Synced();
        synced->second.defeated = synced->second.pendingDefeat = defeated;
    }
}

// An actor from a spawn list gets its key after its init (which runs while it's spawned), so a new one is noticed at
// its first update instead
void CheckNewActor(Actor* actor, Key key) {
    if (sSeenActors.emplace(actor).second) {
        ForgetKey(key);
    }
}

void OnActorInit(Actor* actor) {
    if (gPlayState == nullptr) {
        return;
    }
    CheckScene();
    Key key;
    if (!IsEnabled() || !GetKey(actor, &key)) {
        return;
    }
    sSeenActors.insert(actor);
    ForgetKey(key);
}

void OnActorDestroy(Actor* actor) {
    if (sMirrorBall == actor) {
        sMirrorBall = nullptr;
    }
    if (sDebugBusy == actor) {
        sDebugBusy = nullptr;
    }
    sSeenActors.erase(actor);
    OnBombDestroy(actor);
    sPropRemote.erase(actor);
    sTimeblockEffect.erase(actor);
    sSignParts.erase(actor);
    sGravesPulled.erase(actor);
    sPushedPos.erase(actor);
    sPushedHereUntil.erase(actor);
    sMovedRot.erase(actor);
    sEyeTimer.erase(actor);
    sSkullAction.erase(actor);
    sKingZoraAction.erase(actor);
    if (actor->id == ACTOR_EN_RU1) {
        OnRutoDestroy((EnRu1*)actor);
    }
    OnSpawnedDestroy(actor);
    sDerivedKeys.erase(actor);
    sBreakableKeys.erase(actor);
    sBreakableWasCut.erase(actor);
    sTakenHere.erase(actor);
    for (auto& [key, synced] : sSynced) {
        std::replace(synced.actors.begin(), synced.actors.end(), actor, (Actor*)nullptr);
    }
}

bool GetActorKey(Actor* actor, uint64_t* key) {
    return GetKey(actor, key);
}

double NowMs() {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

uint32_t RoomTime() {
    return (uint32_t)(NowMs() - sRoomSince);
}

void OnFrame() {
    if (!IsEnabled()) {
        return;
    }
    sFrame++;
    CheckScene();
    double now = NowMs();
    // A game that stopped running for a while (others took over its rooms) comes back like someone walking in, and
    // follows them instead of taking the rooms back with the copies it had when it stopped
    if (gPlayState->roomCtx.curRoom.num != sRoom || now - sLastFrameAt > OWN_STALL_MS) {
        sRoom = gPlayState->roomCtx.curRoom.num;
        sRoomSince = now;
    }
    sLastFrameAt = now;
    WatchCutscene();
    if (sFrame % SLOW_TICK == 0) {
        ForgetDeadInEmptyRooms();
        ForgetGoneInEmptyRooms();
        ForgetSyncedInEmptyRooms();
    }
    if (!HasPeers()) {
        return;
    }
    nlohmann::json states = nlohmann::json::array();
    for (auto& [key, synced] : sSynced) {
        CheckSynced(key, synced);
        AddSyncedState(key, synced, states);
    }
    if (!states.empty()) {
        nlohmann::json payload;
        payload["type"] = BOSS_STATE;
        payload["states"] = std::move(states);
        SendToPeers(payload);
    }
    FollowRoomOwnerOffscreen();
    SendEnemyStates();
    if (sFrame % SLOW_TICK == 0) {
        SendBlockPositions();
        SendDeadList();
        SendDefeated();
        SendGoneList();
        ResendSpawns();
        DropOrphanSpawns();
    }
}

// MARK: - Packets

void HandlePacket_ActorState(nlohmann::json& payload) {
    sStateCounters["received"]++;
    if (!IsForThisScene(payload)) {
        sStateCounters["other scene"]++;
        return;
    }
    CheckScene();
    uint32_t sender = payload.value("clientId", (uint32_t)0);
    for (auto& entry : payload["actors"]) {
        Key key = entry[0].get<Key>();
        // Only the room owner's state counts; anyone else is just running their own copy for a moment
        uint32_t owner = KeyOwner(key);
        if (owner != sender) {
            sStateCounters["not owner"]++;
            sStateCounters["last owner seen"] = owner;
            sStateCounters["last sender"] = sender;
            sStateCounters["last frame dropped"] = sFrame;
            continue;
        }
        sStateCounters["applied"]++;
        RemoteEnemy& remote = sRemote[key];
        remote.pos = { entry[1].get<f32>(), entry[2].get<f32>(), entry[3].get<f32>() };
        remote.shapeRotY = entry[4].get<s16>();
        remote.worldRotY = entry[5].get<s16>();
        remote.health = entry[6].get<s16>();
        remote.frame = sFrame;
    }
}

void HandlePacket_Bombs(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    uint32_t sender = payload.value("clientId", (uint32_t)0);
    for (auto& bomb : payload.value("live", nlohmann::json::array())) {
        if (!bomb.is_array() || bomb.size() < 5) {
            continue;
        }
        std::pair<uint32_t, u16> id = { sender, bomb[0].get<u16>() };
        Vec3f pos = { bomb[1].get<f32>(), bomb[2].get<f32>(), bomb[3].get<f32>() };
        auto it = sBombMirrors.find(id);
        if (it == sBombMirrors.end() || it->second.actor->update == nullptr) {
            Actor* actor = Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_EN_BOM, pos.x, pos.y, pos.z, 0, 0, 0,
                                       BOMB_BODY);
            if (actor == nullptr) {
                continue;
            }
            // A bomb only grows to its size in its own update, a few frames in
            Actor_SetScale(actor, 0.01f);
            sMirrorBombActors.insert(actor);
            it = sBombMirrors.insert_or_assign(id, BombMirror{ actor, sFrame }).first;
        }
        EnBom* mirror = (EnBom*)it->second.actor;
        mirror->actor.world.pos = pos;
        mirror->timer = bomb[4].get<s16>();
        // Its own update doesn't run (so nobody here can pick it up), so it flashes from here
        mirror->flashIntensity = (mirror->timer < 30 && (sFrame & 2)) ? 140.0f : 0.0f;
        it->second.lastFrame = sFrame;
    }
    for (auto& ended : payload.value("ended", nlohmann::json::array())) {
        if (!ended.is_array() || ended.size() < 5) {
            continue;
        }
        auto it = sBombMirrors.find({ sender, ended[0].get<u16>() });
        if (it != sBombMirrors.end()) {
            it->second.actor->world.pos = { ended[1].get<f32>(), ended[2].get<f32>(), ended[3].get<f32>() };
            KillBombMirror(it->second, ended[4].get<bool>());
            sBombMirrors.erase(it);
        }
    }
}

void HandlePacket_PropEvent(nlohmann::json& payload) {
    if (!IsForThisScene(payload) || !payload.contains("key") || !payload.contains("kind")) {
        return;
    }
    CheckScene();
    Actor* actor = FindActor(payload["key"].get<Key>());
    if (actor == nullptr || actor->update == nullptr || !IsPropEventActor(actor)) {
        return;
    }
    std::string kind = payload["kind"].get<std::string>();
    nlohmann::json& data = payload["data"];
    if (kind == "pull" && actor->id == ACTOR_BG_HAKA) {
        BgHaka* grave = (BgHaka*)actor;
        if (grave->actionFunc == BgHaka_IdleClosed || grave->actionFunc == BgHaka_IdleLockedClosed) {
            actor->world.rot.y = actor->shape.rot.y + 0x8000;
            grave->actionFunc = BgHaka_Pull;
            sPropRemote.insert(actor);
        }
    } else if (kind == "song" && actor->id == ACTOR_OBJ_TIMEBLOCK && data.is_object()) {
        if (ObjTimeblock_SyncSong(actor, data.value("flag", 0), data.value("alt", 0))) {
            sPropRemote.insert(actor);
        }
    } else if (kind == "moved" && IsPushableStatue(actor) && data.is_object() && data.contains("pos") &&
               data.contains("home") && !IsMovedHere(actor)) {
        auto& pos = data["pos"];
        auto& home = data["home"];
        actor->world.pos = { pos[0].get<f32>(), pos[1].get<f32>(), pos[2].get<f32>() };
        actor->home.pos = { home[0].get<f32>(), home[1].get<f32>(), home[2].get<f32>() };
        if (data.contains("rot") && data["rot"].is_array() && data["rot"].size() == 2) {
            actor->shape.rot.y = data["rot"][0].get<s16>();
            actor->world.rot.y = data["rot"][1].get<s16>();
        }
        sPushedPos[actor] = actor->world.pos;
        sMovedRot[actor] = actor->shape.rot.y;
    } else if (kind == "skulleye" && actor->id == ACTOR_BG_DODOAGO && data.is_object()) {
        BgDodoago* skull = (BgDodoago*)actor;
        s32 eye = data.value("eye", -1);
        if ((eye == BGDODOAGO_EYE_LEFT || eye == BGDODOAGO_EYE_RIGHT) && skull->actionFunc == BgDodoago_WaitExplosives) {
            s32 other = eye == BGDODOAGO_EYE_LEFT ? BGDODOAGO_EYE_RIGHT : BGDODOAGO_EYE_LEFT;
            if (gPlayState->roomCtx.unk_74[other] == 255) {
                // The other eye was lit here already: the mouth opens
                Flags_SetSwitch(gPlayState, actor->params & 0x3F);
                skull->state = 0;
                skull->actionFunc = BgDodoago_OpenJaw;
            } else if (gPlayState->roomCtx.unk_74[eye] == 0) {
                skull->state = (s16)eye;
                skull->actionFunc = BgDodoago_LightOneEye;
                sPropRemote.insert(actor);
            }
            Audio_PlaySfxGeneral(NA_SE_SY_CORRECT_CHIME, &gSfxDefaultPos, 4, &gSfxDefaultFreqAndVolScale,
                                 &gSfxDefaultFreqAndVolScale, &gSfxDefaultReverb);
        }
    } else if (kind == "mweep" && actor->id == ACTOR_EN_KZ) {
        // In the room and free: the camera turns to him like it did for them
        bool watch = actor->room == gPlayState->roomCtx.curRoom.num && IsFreeForCutscene();
        if (EnKz_SyncMweep(actor, gPlayState, watch) && watch) {
            sPropRemote.insert(actor);
        }
    } else if (kind == "eye" && actor->id == ACTOR_BG_MENKURI_EYE) {
        BgMenkuriEye_SyncShot(actor, gPlayState);
        sPropRemote.insert(actor);
    } else if (kind == "cut" && actor->id == ACTOR_EN_KANBAN && data.is_object()) {
        s32 cut = data.value("cut", -1);
        if (cut >= 0 && cut < 16) {
            EnKanban_SyncCut(actor, cut);
            sPropRemote.insert(actor);
        }
    }
}

void HandlePacket_Cutscene(nlohmann::json& payload) {
    if (!IsForThisScene(payload) || !payload.contains("offset") || !payload["offset"].is_number_unsigned() ||
        payload.value("room", -1) != gPlayState->roomCtx.curRoom.num ||
        payload.value("age", -1) != gSaveContext.linkAge) {
        return;
    }
    void* segment = (void*)AnchorImage::FromOffset(payload["offset"].get<uint64_t>());
    if (segment == nullptr || payload.value("check", "") != ScriptCheck(segment) || IsPersonalCutscene(segment)) {
        return;
    }
    if (gPlayState->csCtx.state != CS_STATE_IDLE) {
        // Their cutscene went on into another one
        if (gCoopRemoteCutscene && gPlayState->csCtx.segment != segment) {
            Cutscene_CoopSwitch(gPlayState, segment);
            sCsLastSegment = segment;
            sCsRemoteSegment = segment;
        }
        return;
    }
    if (!IsFreeForCutscene()) {
        return;
    }
    Cutscene_CoopStart(gPlayState, segment);
    sCsRemoteSegment = segment;
    sCsRemotePendingUntil = sFrame + 10;
}

void HandlePacket_Ruto(nlohmann::json& payload) {
    if (!IsForThisScene(payload) || sRutoDriving) {
        return;
    }
    Actor* actor = FindRuto();
    if (actor == nullptr || IsHeldHere(actor)) {
        return;
    }
    EnRu1* ruto = (EnRu1*)actor;
    if (payload.value("gone", false)) {
        sRutoMirrorUntil = 0;
        return;
    }
    ReadVec(payload["pos"], &actor->world.pos);
    actor->shape.rot.y = actor->world.rot.y = payload.value("rot", actor->shape.rot.y);
    actor->velocity = { 0.0f, 0.0f, 0.0f };
    actor->speedXZ = 0.0f;
    if (payload.value("carry", false)) {
        sRutoMirrorUntil = sFrame + 20;
        ruto->drawConfig = std::clamp(payload.value("draw", 1), 0, 2);
        ruto->alpha = std::clamp(payload.value("alpha", 255), 0, 255);
        if (payload.contains("anim") && payload["anim"].is_string()) {
            void* anim = ResolveAnim(payload["anim"].get<std::string>());
            if (anim != nullptr && anim != ruto->skelAnime.animation) {
                Animation_Change(&ruto->skelAnime, (AnimationHeader*)anim, 1.0f, 0.0f,
                                 Animation_GetLastFrame(anim), ANIMMODE_LOOP, -4.0f);
            }
        }
        f32 frame = payload.value("frame", ruto->skelAnime.curFrame);
        if (frame >= 0.0f && frame <= ruto->skelAnime.endFrame) {
            ruto->skelAnime.curFrame = frame;
        }
        return;
    }
    // Put down: she sits where they left her, and anyone can pick her up again
    sRutoMirrorUntil = 0;
    ReadVec(payload["home"], &actor->home.pos);
    int action = payload.value("action", RUTO_LAST_RESTING);
    if (action >= RUTO_FIRST_RESTING && action <= RUTO_LAST_RESTING) {
        ruto->action = action;
    }
    if (payload.contains("rooms") && payload["rooms"].is_array() && payload["rooms"].size() == 2) {
        ruto->roomNum2 = payload["rooms"][0].get<s8>();
        ruto->roomNum3 = payload["rooms"][1].get<s8>();
    }
    ruto->drawConfig = 1;
    ruto->alpha = 255;
    actor->gravity = 0.0f;
    actor->minVelocityY = 0.0f;
}

void HandlePacket_ActorSpawn(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    uint32_t sender = payload.value("clientId", (uint32_t)0);
    Key key = payload["key"].get<Key>();
    s16 actorId = payload["id"].get<s16>();
    if (!IsSpawnedKey(key) || sender == Anchor::Instance->ownClientId || !IsSpawnable(actorId) ||
        sDead.contains(key) || FindActor(key) != nullptr) {
        return;
    }
    auto& pos = payload["pos"];
    auto& rot = payload["rot"];
    Actor* actor = Actor_Spawn(&gPlayState->actorCtx, gPlayState, actorId, pos[0].get<f32>(), pos[1].get<f32>(),
                               pos[2].get<f32>(), rot[0].get<s16>(), rot[1].get<s16>(), rot[2].get<s16>(),
                               payload["params"].get<s16>());
    if (actor == nullptr) {
        return;
    }
    actor->room = payload["room"].get<s8>();
    sDerivedKeys[actor] = key;
    sSpawnOwner[key] = sender;
}

void HandlePacket_ActorHealth(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    Key key = payload["key"].get<Key>();
    s16 health = payload["health"].get<s16>();
    Actor* actor = FindActor(key);
    if (actor != nullptr && actor->update != nullptr && IsSyncedEnemy(actor) && health < actor->colChkInfo.health) {
        actor->colChkInfo.health = MAX(health, 0);
        sLastHealth[key] = actor->colChkInfo.health;
        if (actor->colChkInfo.health == 0) {
            sRemoteZero.emplace(key, sFrame);
        }
    }
}

void HandlePacket_ActorKill(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    bool withEffect = payload.value("effect", false);
    for (auto& entry : payload["actors"]) {
        Key key = entry.get<Key>();
        sDead.insert(key);
        Actor* actor = FindActor(key);
        // An enemy that got to 0 health here by itself is already playing its own death
        if (actor != nullptr && actor->update != nullptr &&
            (IsSyncedEnemy(actor) || (IsSpawnedKey(key) && !OwnsKey(key))) && !sKilledHere.contains(key) &&
            (actor->colChkInfo.health > 0 || sRemoteZero.contains(key))) {
            KillEnemy(actor, withEffect);
        }
    }
}

void HandlePacket_BlockPush(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    Key key = payload["key"].get<Key>();
    Actor* actor = FindActor(key);
    if (actor == nullptr || actor->id != ACTOR_OBJ_OSHIHIKI || actor->update == nullptr) {
        return;
    }
    ObjOshihiki* block = (ObjOshihiki*)actor;
    Block& tracked = TrackBlock(actor, key);
    if (IsBlockIdle(block) && tracked.pendingPushes.empty()) {
        ApplyBlockPush(block, tracked, payload);
    } else {
        tracked.pendingPushes.push_back(payload);
    }
}

// The state-synced actor a packet is about, if this game has it
static Synced* FindSynced(nlohmann::json& payload, Key* key) {
    if (!IsForThisScene(payload)) {
        return nullptr;
    }
    CheckScene();
    *key = payload["key"].get<Key>();
    auto it = sSynced.find(*key);
    return it == sSynced.end() || Leader(it->second) == nullptr ? nullptr : &it->second;
}

// One fight's state from a BOSS_STATE
static void HandleSyncedState(nlohmann::json& payload, uint32_t sender) {
    Key key;
    Synced* synced = FindSynced(payload, &key);
    if (synced == nullptr) {
        return;
    }
    if (KeyOwner(key) != sender) {
        synced->dropped["not owner"]++;
        return;
    }
    // A late packet mustn't undo a newer one. One from long before is the room owner starting over (its copy of the
    // actor spawned again).
    uint32_t seq = payload.value("seq", 0u);
    if (seq <= synced->seq && sender == synced->seqFrom && synced->seq - seq < SYNC_SEQ_RESTART) {
        synced->dropped["old"]++;
        return;
    }
    synced->seq = seq;
    synced->seqFrom = sender;

    // After this player hit it, wait for the room owner to take the hit
    if (sFrame < synced->holdUntil) {
        uint32_t taken = 0;
        for (auto& ack : payload.value("acks", nlohmann::json::array())) {
            if (ack[0].get<uint32_t>() == Anchor::Instance->ownClientId) {
                taken = ack[1].get<uint32_t>();
            }
        }
        if (taken < synced->hitSeq) {
            synced->dropped["hold"]++;
            return;
        }
        synced->holdUntil = 0;
    }

    // Anything this frame did goes out before the room owner's state replaces it
    CheckSynced(key, *synced);
    Actor* leader = Leader(*synced);
    if (sFrame < synced->holdUntil || !IsFighting(leader, *synced->def) || IsDefeated(leader, *synced->def)) {
        synced->dropped[sFrame < synced->holdUntil ? "hit" : "not fighting"]++;
        return;
    }
    ApplyGroupSnapshot(*synced, payload["members"]);
    Remember(*synced);
}

void HandlePacket_BossState(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    uint32_t sender = payload.value("clientId", (uint32_t)0);
    for (auto& state : payload["states"]) {
        state["sceneNum"] = payload["sceneNum"];
        HandleSyncedState(state, sender);
    }
}

void HandlePacket_BossHit(nlohmann::json& payload) {
    Key key;
    Synced* synced = FindSynced(payload, &key);
    if (synced == nullptr || !OwnsKey(key)) {
        return;
    }
    uint32_t hit = payload.value("hit", 0u);
    uint32_t& taken = synced->hitsTaken[payload.value("clientId", (uint32_t)0)];
    if (hit <= taken) {
        return;
    }
    taken = hit;
    // The room owner carries on from the state the hit left it in
    CheckSynced(key, *synced);
    Actor* leader = Leader(*synced);
    if (IsFighting(leader, *synced->def) && !IsDefeated(leader, *synced->def)) {
        ApplyGroupSnapshot(*synced, payload["members"]);
        Remember(*synced);
    }
}

void HandlePacket_BossDefeated(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    Key key = payload["key"].get<Key>();
    Synced& synced = sSynced[key];
    if (synced.defeated) {
        return;
    }
    synced.defeated = true;
    Actor* leader = Leader(synced);
    if (leader == nullptr) {
        // Not updated here yet
        Actor* actor = FindActor(key);
        const StateSyncDef* def = actor != nullptr && actor->update != nullptr ? FindDef(actor) : nullptr;
        if (def == nullptr || def->isMember) {
            synced.pendingDefeat = true;
            return;
        }
        synced.def = def;
        FindMembers(synced, actor);
        leader = actor;
    }
    if (IsDefeated(leader, *synced.def)) {
        return;
    }
    if (IsFighting(leader, *synced.def)) {
        StartDefeat(synced, leader);
    } else {
        synced.pendingDefeat = true;
    }
}

void HandlePacket_PropBreak(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    bool cut = payload.value("cut", false);
    bool effect = payload.value("effect", false);
    Player* player = GET_PLAYER(gPlayState);
    for (auto& entry : payload["props"]) {
        Key key = entry.get<Key>();
        if (!cut) {
            sGone.insert(key);
        }
        Actor* actor = FindActor(key);
        if (actor == nullptr || actor->update == nullptr || !IsBreakable(actor) || sTakenHere.contains(actor) ||
            player->heldActor == actor || (cut && IsCut(actor))) {
            continue;
        }
        BreakHere(actor, cut, effect);
        if (cut) {
            sBreakableWasCut[actor] = true;
        }
    }
}

void HandlePacket_BlockPos(nlohmann::json& payload) {
    if (!IsForThisScene(payload)) {
        return;
    }
    CheckScene();
    uint32_t sender = payload.value("clientId", (uint32_t)0);
    for (auto& entry : payload["blocks"]) {
        Key key = entry[0].get<Key>();
        Actor* actor = FindActor(key);
        if (actor == nullptr || actor->id != ACTOR_OBJ_OSHIHIKI || actor->update == nullptr) {
            continue;
        }
        ObjOshihiki* block = (ObjOshihiki*)actor;
        Block& tracked = TrackBlock(actor, key);
        Vec3f pos = { entry[1].get<f32>(), entry[2].get<f32>(), entry[3].get<f32>() };
        if (!IsBlockIdle(block) || !tracked.pendingPushes.empty() ||
            sFrame - tracked.lastPushFrame < BLOCK_SETTLE_FRAMES ||
            Math3D_Vec3fDistSq(&actor->world.pos, &pos) <= 1.0f) {
            continue;
        }
        // A moved block beats one that was never touched (a player who just walked in); otherwise the room owner wins
        bool untouched = Math3D_Vec3fDistSq(&actor->world.pos, &tracked.spawnPos) <= 1.0f;
        if (!untouched && sender != RoomOwner(KeyRoom(key))) {
            continue;
        }
        actor->home.pos = pos;
        actor->world.pos = pos;
        // Lands it on whatever is under the new spot
        ObjOshihiki_SetupFall(block, gPlayState);
    }
}

// MARK: - Tests

#ifdef __EMSCRIPTEN__
// For automated browser tests (tools/web-test)
namespace {

// The collider each test hit goes to, by def name and group member
struct DebugTarget {
    const char* name;
    int member;
    size_t collider;
};

const DebugTarget sDebugTargets[] = {
    { "Gohma", 0, offsetof(BossGoma, collider) },
    { "King Dodongo", 0, offsetof(BossDodongo, collider) },
    { "Phantom Ganon", 0, offsetof(BossGanondrof, colliderBody) },
    { "Volvagia", 0, offsetof(BossFd, collider) },
    { "Volvagia", 1, offsetof(BossFd2, collider) },
    { "Bongo Bongo", 0, offsetof(BossSst, colliderCyl) },
    { "Bongo Bongo", 1, offsetof(BossSst, colliderJntSph) },
    { "Bongo Bongo", 2, offsetof(BossSst, colliderJntSph) },
    { "Iron Knuckle", 0, offsetof(EnIk, bodyCollider) },
    { "Stalfos", 0, offsetof(EnTest, bodyCollider) },
    { "Lizalfos", 0, offsetof(EnZf, bodyCollider) },
    { "Dead Hand", 0, offsetof(EnDh, collider2) },
    { "Bari", 0, offsetof(EnVali, bodyCollider) },
    { "Wolfos", 0, offsetof(EnWf, colliderCylinderBody) },
    { "Redead", 0, offsetof(EnRd, collider) },
    { "Freezard", 0, offsetof(EnFz, collider1) },
    { "Barinade", 0, offsetof(BossVa, colliderBody) },
    { "Barinade", 1, offsetof(BossVa, colliderSph) },
    { "Barinade", 2, offsetof(BossVa, colliderSph) },
    { "Barinade", 3, offsetof(BossVa, colliderSph) },
    { "Barinade", 4, offsetof(BossVa, colliderSph) },
    { "Morpha", 0, offsetof(BossMo, coreCollider) },
    { "Morpha", 1, offsetof(BossMo, tentCollider) },
    { "Morpha", 2, offsetof(BossMo, tentCollider) },
    { "Twinrova", 0, offsetof(BossTw, collider) },
    { "Ganondorf", 0, offsetof(BossGanon, collider) },
    { "Ganon", 0, offsetof(BossGanon2, unk_424) },
};

// Things that happen to a fight only on the game of the player who did them, other than collider hits
struct DebugPoke {
    const char* name;
    int member;
    bool (*poke)(Actor* actor); // false if it can't happen right now
};

// What the other sister's beam does when it's reflected into her (BossTw_ShootBeam)
bool DebugTwinrovaBeamHit(Actor* actor) {
    BossTw* sister = (BossTw*)actor;
    if (sister->actionFunc != BossTw_FlyTo && sister->actionFunc != BossTw_TurnToPlayer &&
        sister->actionFunc != BossTw_Laugh && sister->actionFunc != BossTw_FinishBeamShoot) {
        return false;
    }
    BossTw_SetupHitByBeam(sister, gPlayState);
    actor->colChkInfo.health++;
    return true;
}

const DebugPoke sDebugPokes[] = {
    // Swallows a bomb
    { "King Dodongo", 0,
      [](Actor* actor) {
          BossDodongo* kd = (BossDodongo*)actor;
          if (kd->actionFunc != BossDodongo_Inhale) {
              return false;
          }
          BossDodongo_SetupExplode(kd);
          return true;
      } },
    // Hanging from the ceiling out of the camera's view, it doesn't update; a player walking up would look at it
    { "Bari", 0,
      [](Actor* actor) {
          actor->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
          return true;
      } },
    // One of its hands grabs this game's Link
    { "Dead Hand", 0,
      [](Actor* actor) {
          if (((EnDh*)actor)->actionFunc != EnDh_Wait || actor->params != ENDH_WAIT_UNDERGROUND) {
              return false;
          }
          actor->params = ENDH_START_ATTACK_GRAB;
          return true;
      } },
    // A beam this game's Link reflected hits Kotake (or Koume)
    { "Twinrova", 1, [](Actor* actor) { return DebugTwinrovaBeamHit(actor); } },
    { "Twinrova", 2, [](Actor* actor) { return DebugTwinrovaBeamHit(actor); } },
    // A charged shield blast reaches Twinrova
    { "Twinrova", 0,
      [](Actor* actor) {
          BossTw* tw = (BossTw*)actor;
          if (tw->actionFunc == BossTw_Wait || tw->actionFunc == BossTw_TwinrovaStun) {
              return false;
          }
          tw->twinrovaStun = 1;
          return true;
      } },
    // This game's light ball gets back to him
    { "Ganondorf", 0,
      [](Actor* actor) {
          BossGanon* gdf = (BossGanon*)actor;
          if (gdf->actionFunc != BossGanon_Wait && gdf->actionFunc != BossGanon_PlayTennis &&
              gdf->actionFunc != BossGanon_ChargeLightBall) {
              return false;
          }
          BossGanon_SetupHitByLightBall(gdf, gPlayState);
          return true;
      } },
};

// The def name in "name" or "name@index"
std::string DefName(const char* name) {
    std::string defName = name;
    return defName.substr(0, defName.find('@'));
}

// A state-synced actor that leads its group, by its def's name: the first one, or "name@index" for the one with
// that spawn list index
Actor* FindSyncedLeader(const char* name, const StateSyncDef** def) {
    if (gPlayState == nullptr) {
        return nullptr;
    }
    const char* at = strchr(name, '@');
    int index = at != nullptr ? atoi(at + 1) : -1;
    for (int category = 0; category < ACTORCAT_MAX; category++) {
        for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr; actor = actor->next) {
            const StateSyncDef* found = FindDef(actor);
            Key key;
            if (actor->update != nullptr && found != nullptr && !found->isMember && DefName(name) == found->name &&
                (index < 0 || (GetKey(actor, &key) && (s16)(key & 0xFFFF) == index))) {
                *def = found;
                return actor;
            }
        }
    }
    return nullptr;
}

Actor* FindSyncedMember(const char* name, int member, const StateSyncDef** def) {
    Actor* leader = FindSyncedLeader(name, def);
    if (leader == nullptr || member == 0) {
        return leader;
    }
    if (member > (int)(*def)->members.size()) {
        return nullptr;
    }
    Actor* actor = (*def)->members[member - 1].find(leader);
    *def = (*def)->members[member - 1].def;
    return actor != nullptr && actor->update != nullptr ? actor : nullptr;
}

nlohmann::json DebugState(Actor* actor, const StateSyncDef& def) {
    return { { "action", IsDefeated(actor, def) ? -2 : IsFighting(actor, def) ? ActionIndex(actor, def) : -1 },
             { "fighting", IsFighting(actor, def) },
             { "defeated", IsDefeated(actor, def) },
             { "health", ReadHealth(actor, def) },
             { "x", actor->world.pos.x },
             { "y", actor->world.pos.y },
             { "z", actor->world.pos.z },
             { "frame", def.skelAnimes.empty() ? 0.0f : ((SkelAnime*)((u8*)actor + def.skelAnimes[0]))->curFrame },
             { "more", def.debug != nullptr ? def.debug(actor) : nlohmann::json() } };
}

} // namespace
#endif

} // namespace AnchorActorSync

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

using namespace AnchorActorSync;

extern "C" {

EMSCRIPTEN_KEEPALIVE const char* web_debug_actor_sync(void) {
    static std::string out;
    nlohmann::json list = nlohmann::json::array();
    if (gPlayState != nullptr && Anchor::Instance != nullptr) {
        for (int category : { ACTORCAT_ENEMY, ACTORCAT_PROP, ACTORCAT_BOSS }) {
            for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr;
                 actor = actor->next) {
                uint64_t key;
                if (!AnchorActorSync::GetActorKey(actor, &key) ||
                    (category == ACTORCAT_PROP && actor->id != ACTOR_OBJ_OSHIHIKI && !IsBreakable(actor))) {
                    continue;
                }
                s16 index = (s16)(key & 0xFFFF);
                // Frames since the room owner's last state for it arrived, and since this game last sent one
                auto remote = sRemote.find(key);
                auto sent = sSent.find(key);
                int remoteAge = remote == sRemote.end() ? -1 : (int)(sFrame - remote->second.frame);
                int sentAge = sent == sSent.end() ? -1 : (int)(sFrame - sent->second.frame);
                list.push_back({ { "room", actor->room },
                                 { "index", index },
                                 { "id", actor->id },
                                 { "x", actor->world.pos.x },
                                 { "y", actor->world.pos.y },
                                 { "z", actor->world.pos.z },
                                 { "rotY", actor->shape.rot.y },
                                 { "health", actor->colChkInfo.health },
                                 { "alive", actor->update != nullptr },
                                 { "cut", IsBreakable(actor) && IsCut(actor) },
                                 { "remoteAge", remoteAge },
                                 { "sentAge", sentAge },
                                 { "dead", sDead.contains(key) } });
            }
        }
    }
    out = list.dump();
    return out.c_str();
}

// What became of incoming enemy states (tests)
EMSCRIPTEN_KEEPALIVE const char* web_debug_actor_state_counters(void) {
    static std::string out;
    nlohmann::json counters = sStateCounters;
    counters["frame"] = sFrame;
    out = counters.dump();
    return out.c_str();
}

// Who runs the enemies of a room of this scene (0 without a game)
EMSCRIPTEN_KEEPALIVE int web_debug_room_owner(int room) {
    if (gPlayState == nullptr || Anchor::Instance == nullptr) {
        return 0;
    }
    return (int)RoomOwner((s8)room);
}

static Actor* WebDebug_FindActor(int room, int index) {
    if (gPlayState == nullptr) {
        return nullptr;
    }
    for (int category = 0; category < ACTORCAT_MAX; category++) {
        for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr; actor = actor->next) {
            uint64_t key;
            if (actor->room == room && AnchorActorSync::GetActorKey(actor, &key) && (s16)(key & 0xFFFF) == index) {
                return actor;
            }
        }
    }
    return nullptr;
}

// Every state-synced fight here: its def's name, key, owner, action (index into its fight actions; -1 when not
// fighting, -2 when defeated), health, position and animation frame, and the same for its group's members
EMSCRIPTEN_KEEPALIVE const char* web_debug_synced(void) {
    static std::string out;
    nlohmann::json list = nlohmann::json::array();
    if (gPlayState != nullptr && Anchor::Instance != nullptr) {
        for (int category = 0; category < ACTORCAT_MAX; category++) {
            for (Actor* actor = gPlayState->actorCtx.actorLists[category].head; actor != nullptr;
                 actor = actor->next) {
                const StateSyncDef* def = FindDef(actor);
                Key key;
                if (actor->update == nullptr || def == nullptr || def->isMember || !GetKey(actor, &key)) {
                    continue;
                }
                nlohmann::json entry = DebugState(actor, *def);
                entry["name"] = def->name;
                entry["room"] = actor->room;
                entry["index"] = (s16)(key & 0xFFFF);
                entry["ptr"] = (uintptr_t)actor;
                entry["owner"] = IsEnabled() && OwnsRoom(actor->room);
                auto synced = sSynced.find(key);
                if (synced != sSynced.end()) {
                    nlohmann::json taken = nlohmann::json::object();
                    for (auto& [clientId, hit] : synced->second.hitsTaken) {
                        taken[std::to_string(clientId)] = hit;
                    }
                    entry["sync"] = { { "seq", synced->second.seq },
                                      { "applied", synced->second.applied },
                                      { "sent", synced->second.sentSeq },
                                      { "from", synced->second.seqFrom },
                                      { "dropped", synced->second.dropped },
                                      { "skipped", synced->second.skipped },
                                      { "actors", synced->second.actors.size() },
                                      { "hits", synced->second.hitSeq },
                                      { "holding", sFrame < synced->second.holdUntil },
                                      { "taken", taken },
                                      { "updates", synced->second.updates },
                                      { "ptrs", [&] {
                                           nlohmann::json ptrs = nlohmann::json::array();
                                           for (Actor* a : synced->second.actors) {
                                               ptrs.push_back((uintptr_t)a);
                                           }
                                           return ptrs;
                                       }() } };
                }
                nlohmann::json members = nlohmann::json::array();
                for (const GroupMember& member : def->members) {
                    Actor* found = member.find(actor);
                    nlohmann::json state = nullptr;
                    if (found != nullptr && found->update != nullptr) {
                        state = DebugState(found, *member.def);
                        state["ptr"] = (uintptr_t)found;
                    }
                    members.push_back(state);
                }
                entry["members"] = members;
                list.push_back(entry);
            }
        }
    }
    out = list.dump();
    return out.c_str();
}

// Hit a state-synced actor on the next frame, as if with an attack with these damage flags (e.g. 1: Deku Nut,
// 0x100: Kokiri Sword slash). Part is the collider element. What the hit does is up to the actor's own code.
EMSCRIPTEN_KEEPALIVE int web_debug_synced_hit(const char* name, int member, int part, int dmgFlags) {
    static ColliderInfo attack;
    static Collider attacker;
    const StateSyncDef* def;
    Actor* actor = FindSyncedMember(name, member, &def);
    if (actor == nullptr) {
        return 0;
    }
    for (const DebugTarget& target : sDebugTargets) {
        if (DefName(name) != target.name || target.member != member) {
            continue;
        }
        Collider* collider = (Collider*)((u8*)actor + target.collider);
        ColliderInfo* info = nullptr;
        switch (collider->shape) {
            case COLSHAPE_JNTSPH:
                info = part < ((ColliderJntSph*)collider)->count ? &((ColliderJntSph*)collider)->elements[part].info
                                                                  : nullptr;
                break;
            case COLSHAPE_CYLINDER:
                info = &((ColliderCylinder*)collider)->info;
                break;
            case COLSHAPE_TRIS:
                info = part < ((ColliderTris*)collider)->count ? &((ColliderTris*)collider)->elements[part].info
                                                                : nullptr;
                break;
            case COLSHAPE_QUAD:
                info = &((ColliderQuad*)collider)->info;
                break;
        }
        if (info == nullptr) {
            return 0;
        }
        attacker.actor = &GET_PLAYER(gPlayState)->actor;
        attack.toucher.dmgFlags = dmgFlags;
        attack.toucher.damage = 2;
        collider->acFlags |= AC_HIT;
        collider->ac = attacker.actor;
        info->bumperFlags |= BUMP_HIT;
        info->acHit = &attacker;
        info->acHitInfo = &attack;
        CollisionCheck_ApplyDamage(gPlayState, &gPlayState->colChkCtx, collider, info);
        return 1;
    }
    return 0;
}

// Something only the player who does it sees (sDebugPokes), e.g. King Dodongo swallowing a bomb
EMSCRIPTEN_KEEPALIVE int web_debug_synced_poke(const char* name, int member) {
    const StateSyncDef* def;
    Actor* actor = FindSyncedMember(name, member, &def);
    for (const DebugPoke& poke : sDebugPokes) {
        if (actor != nullptr && DefName(name) == poke.name && poke.member == member) {
            return poke.poke(actor);
        }
    }
    return 0;
}

// Defeat a state-synced fight here, the way a game that didn't land the blow does
EMSCRIPTEN_KEEPALIVE int web_debug_synced_defeat(const char* name) {
    const StateSyncDef* def;
    Actor* actor = FindSyncedLeader(name, &def);
    if (actor == nullptr || def->defeat == nullptr || !IsFighting(actor, *def)) {
        return 0;
    }
    return def->defeat(actor);
}

EMSCRIPTEN_KEEPALIVE int web_debug_synced_set_health(const char* name, int member, int health) {
    const StateSyncDef* def;
    Actor* actor = FindSyncedMember(name, member, &def);
    if (actor == nullptr) {
        return 0;
    }
    WriteHealth(actor, *def, health);
    return 1;
}

// The height of the floor below a point, and whether it's a pit Link would void out in (-32000 for no floor)
EMSCRIPTEN_KEEPALIVE const char* web_debug_floor(float x, float y, float z) {
    static std::string out;
    CollisionPoly* poly = nullptr;
    s32 bgId;
    Vec3f pos = { x, y, z };
    f32 floorY = BgCheck_EntityRaycastFloor5(gPlayState, &gPlayState->colCtx, &poly, &bgId, nullptr, &pos);
    // The floor properties Link voids out on (see Player_HandleExitsAndVoids)
    u32 property = poly != nullptr ? func_80041EA4(&gPlayState->colCtx, poly, bgId) : 0;
    bool pit = property == FLOOR_PROPERTY_5 || property == FLOOR_PROPERTY_12;
    out = nlohmann::json({ { "y", floorY }, { "pit", pit } }).dump();
    return out.c_str();
}

// Whether a textbox is open (boss intros wait for theirs to be read)
EMSCRIPTEN_KEEPALIVE int web_debug_textbox_open(void) {
    return gPlayState != nullptr && Message_GetState(&gPlayState->msgCtx) != TEXT_STATE_NONE;
}

// Close the textbox that's open, if any. Returns whether one was open.
EMSCRIPTEN_KEEPALIVE int web_debug_close_textbox(void) {
    if (gPlayState == nullptr || Message_GetState(&gPlayState->msgCtx) == TEXT_STATE_NONE) {
        return 0;
    }
    Message_CloseTextbox(gPlayState);
    return 1;
}

// Defeat an enemy the way its own death code does
EMSCRIPTEN_KEEPALIVE int web_debug_actor_defeat(int room, int index) {
    Actor* actor = WebDebug_FindActor(room, index);
    if (actor == nullptr || actor->update == nullptr) {
        return 0;
    }
    actor->colChkInfo.health = 0;
    GameInteractor_ExecuteOnEnemyDefeat(actor);
    Actor_Kill(actor);
    return 1;
}

EMSCRIPTEN_KEEPALIVE int web_debug_actor_set_health(int room, int index, int health) {
    Actor* actor = WebDebug_FindActor(room, index);
    if (actor == nullptr || actor->update == nullptr) {
        return 0;
    }
    actor->colChkInfo.health = health;
    return 1;
}

// Start a push the way Link does; quarter 0-3 picks the direction
EMSCRIPTEN_KEEPALIVE int web_debug_block_push(int room, int index, int quarter) {
    Actor* actor = WebDebug_FindActor(room, index);
    if (actor == nullptr || actor->id != ACTOR_OBJ_OSHIHIKI || actor->update == nullptr) {
        return 0;
    }
    ObjOshihiki* block = (ObjOshihiki*)actor;
    if (block->actionFunc != ObjOshihiki_OnScene && block->actionFunc != ObjOshihiki_OnActor) {
        return 0;
    }
    block->dyna.unk_158 = (s16)(quarter * 0x4000);
    block->dyna.unk_150 = 1.0f;
    block->direction = 1.0f;
    block->timer = 0;
    ObjOshihiki_SetupPush(block, gPlayState);
    return 1;
}

// Act as if this game's Link were talking to an actor (on: 1) or not (0), for the people and animals that stop
// following the room owner's state then
EMSCRIPTEN_KEEPALIVE int web_debug_npc_busy(int room, int index, int on) {
    Actor* actor = WebDebug_FindActor(room, index);
    if (actor == nullptr || actor->update == nullptr) {
        return 0;
    }
    sDebugBusy = on ? actor : nullptr;
    return 1;
}

// Hit a pot, bush or rock on the next frame, as if with an attack with these damage flags (0x200: a Master Sword
// slash, 0x40: the hammer); or drop one of the floor tiles in Ganondorf's room
EMSCRIPTEN_KEEPALIVE int web_debug_prop_hit(int room, int index, int dmgFlags) {
    static ColliderInfo attack;
    static Collider attacker;
    Actor* actor = WebDebug_FindActor(room, index);
    if (actor == nullptr || actor->update == nullptr || !IsBreakable(actor)) {
        return 0;
    }
    if (actor->id == ACTOR_BG_GANON_OTYUKA) {
        // A floor tile in Ganondorf's room: dropped, like his pound drops it
        ((BgGanonOtyuka*)actor)->isFalling = true;
        return 1;
    }
    ColliderCylinder* collider = actor->id == ACTOR_OBJ_TSUBO  ? &((ObjTsubo*)actor)->collider
                                 : actor->id == ACTOR_EN_KUSA ? &((EnKusa*)actor)->collider
                                                              : &((EnIshi*)actor)->collider;
    attacker.actor = &GET_PLAYER(gPlayState)->actor;
    attack.toucher.dmgFlags = dmgFlags;
    attack.toucher.damage = 2;
    collider->base.acFlags |= AC_HIT;
    collider->base.ac = attacker.actor;
    collider->info.bumperFlags |= BUMP_HIT;
    collider->info.acHit = &attacker;
    collider->info.acHitInfo = &attack;
    return 1;
}
}
#endif
