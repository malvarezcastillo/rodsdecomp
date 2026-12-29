Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function GetMidpoint(unit1, unit2) -- lines 1003-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1021-1083
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  LoadMesData("s0102e.msg")
  DPRINT("before a camera")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, 0.3179, 1.5078, -2.366)
  SetUnitDir(0, 0)
  HideParty(1, true)
  HideParty(2, true)
  DPRINT("before a camera")
  local1.EMOON_GIDA = 96
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_BAT = 90
  local1.EMOON_NORMAL = 96
  local1.BOSSa = LoadUnit(19, 53)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local2 - 0.7, local3, local4 + 0.7)
  DPRINT("before a camera")
  RegistTalkInfoL("チンピラ ", "Hoodlum　", "Hoodlum　", local1.BOSSa)
  SetUnitDir(local1.BOSSa, 2)
  SetUnitScriptFile(local1.BOSSa, "/script/sub04/sub_0102f.lbn")
  DPRINT("before a camera")
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(115)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(60, -0.6, 0, 0.6, true)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSSa, 0, 1, 110)
  PlaySe(41)
  WaitTime(1.5)
  MoveUnit(local1.BOSSa, 0.45, 0, -0.45, true)
  MoveCamera(30, 0.4, 0, -0.4, true)
  WaitMoveUnit(local1.BOSSa)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(local1.BOSSa, 0.1, 0, -0.1, true)
  WaitMoveUnit(local1.BOSSa)
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  WaitFrame(10)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(143)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  Fadein(true, false, 10)
  MoveCamera(30, 0.15, 0, -0.15, true)
  local1.frm = 15
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.x01, local1.y, local1.z01 = GetUnitPos(0)
  local1.x01 = local1.x01 + 0.15
  local1.z01 = local1.z01 - 0.15
  while local1.frm > 0 do
    local1.r = (15 - local1.frm) / 15
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(0, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.2)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(local1.BOSSa, 25, 1, 110)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetBgmVolume(0, 120)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  SetUnitPos(local1.BOSSa, local2 - 0.2, local3, local4 + 0.2)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitFade()
  OffGameFlag(4000)
end
