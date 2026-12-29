Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1001-1063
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

  local local3, local4, local5

  local function GetMidpoint(unit1, unit2) -- lines 1071-1085
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0057e.msg")
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitPos(0, 7.2178, 0.0078, -4.0654)
  local3, local4, local5 = GetMidpoint(0, 0)
  SetUnitPos(local1.VISERUK, local3 + 0.2, local4, local5 - 0.2)
  SetUnitPos(local1.LICIRU, local3 - 0.2, local4, local5 - 0.3)
  SetUnitDir(0, 0)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(local1.LICIRU, 0)
  HideParty(1, true)
  HideParty(2, true)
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
  local1.BOSSa = LoadUnit(19, 71)
  local1.ari1 = LoadUnit(19, 12)
  local1.ari2 = LoadUnit(19, 13)
  local1.ari3 = LoadUnit(19, 14)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local3, local4, local5 + 1.8)
  SetUnitPos(local1.ari1, local3, local4, local5 + 1)
  SetUnitPos(local1.ari2, local3 - 0.3, local4, local5 + 1.4)
  SetUnitPos(local1.ari3, local3 + 0.3, local4, local5 + 1.2)
  SetUnitDir(local1.ari3, 1)
  SetUnitDir(local1.BOSSa, 2)
  SetUnitScriptFile(local1.BOSSa, "/script/sub02/sub_0057f.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.8)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.3)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1.5)
  MoveCamera(60, 0, 0, 1, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, 0.5, true)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  MoveCamera(50, 0, 0, -1.5, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  SetMes(2)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(3)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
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
  WaitFade()
  OffGameFlag(4000)
end
