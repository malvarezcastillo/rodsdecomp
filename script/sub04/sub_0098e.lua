Fadeout(true, true, 0, 60)
WaitFade()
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

  LoadMesData("s0098e.msg")
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5)
  local1.HEROINE = LoadUnit(1, 32)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitPos(0, 0.104, 0.0078, 1.6624)
  SetUnitPos(local1.VISERUK, 0.304, 0.0078, 2.1135)
  SetUnitPos(local1.HEROINE, -0.2473, 0.0078, 2.1042)
  SetUnitDir(0, 3)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.HEROINE, 3)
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
  local1.BOSS = LoadUnit(19, 68)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.BOSS, local3, local4, local5 - 1.15)
  SetUnitOffset(local1.BOSS, 0, 0.85, 0)
  SetUnitDir(local1.BOSS, 0)
  SetUnitScriptFile(local1.BOSS, "/script/sub04/sub_0098f.lbn")
  SetEventMoveSpeedRate(local1.BOSS, 1)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.15)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  PlaySe(73)
  WaitTime(0.5)
  PlaySe(73)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitOffset(local1.BOSS)
  local1.x, local1.dummy, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  PlaySe(73)
  local1.cnt = 180
  SetBgmVolume(0, 120)
  while local1.cnt > 0 do
    local1.y = local1.y - 0.005
    if local1.cnt == 120 then
      local1.efe = CreateEffect(local1.x, 0.1, local1.z, 2, 88, true, 2)
      PlaySe(411)
    end
    if local1.cnt == 70 then
      PlaySe(411)
    end
    SetUnitOffset(local1.BOSS, 0, local1.y, 0)
    SetCameraPos(local1.x, local1.y, local1.z + -0.25)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
    if local1.cnt == 20 then
      PlaySe(411)
    end
  end
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.VISERUK, 3)
  WaitFrame(30)
  PlaySe(411)
  WaitFrame(15)
  DeleteEffect(local1.cnt)
  WaitTime(0.5)
  local3, local4, local5 = GetUnitPos(0)
  MoveCamera(20, local3, local4, local5)
  WaitMoveCamera()
  SetMes(5)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(6)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetMes(7)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
