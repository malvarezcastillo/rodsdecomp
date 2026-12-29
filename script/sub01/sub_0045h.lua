Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1001-1057
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function GetMidpoint(unit1, unit2) -- lines 1065-1079
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1083-1121
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  LoadMesData("s0045h.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, -9.4417, 0.0078, 5.4946)
  SetUnitDir(0, 2)
  local1.RUCIFY = LoadUnit(2, 1)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local3 + 0.3, local4, local5 + 0.2)
  SetUnitDir(local1.RUCIFY, 3)
  local1.EMOON_GIDA = 96
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  SetWorkValue(1, GetChrType(1))
  SetWorkValue(2, GetChrType(2))
  PartyOut(1)
  PartyOut(2)
  local1.BOSSa = LoadUnit(19, 128)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local3 + 0.1, local4, local5 - 1.2)
  SetUnitScriptFile(local1.BOSSa, "/script/sub01/sub_0045i.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.6)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.2)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 0, local1.EMOON_NORMAL)
  PlaySe(41)
  WaitTime(local1.WAIT_SHORT)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local3, local4, local5 = GetUnitPos(local1.BOSSa)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_NORMAL)
  WaitTime(local1.WAIT_TENGO)
  local3, local4, local5 = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 15, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  PushBackUnit(local1.RUCIFY, 0.002, 0.002)
  WaitTime(local1.WAIT_TENNI)
  StartEmotion(local1.RUCIFY, 15, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  PushBackUnit(local1.RUCIFY, 0.003, 0.003)
  WaitTime(local1.WAIT_TENNI)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(0, 1)
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 5, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 10, 2.5)
  WaitTime(4)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(0, false)
  PlaySe(53)
  SetMes(11)
  WaitTime(local1.WAIT_TENGO)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitDir(0, 2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(local1.WAIT_TENGO)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  ClearTalkInfo()
  DispExtraCharacter(true)
  PartyIn(1, 2)
  UnitStatusDying(1)
  HideParty(1, true)
  HideParty(1, false)
  PlacePartyNearHero()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(846)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
