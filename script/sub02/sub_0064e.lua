Fadeout(true, true, 0, 60)
WaitTime(0.5)
DeleteAllEnemy()
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1061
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

  local function GetMidpoint(unit1, unit2) -- lines 1071-1085
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0064e.msg")
  local1.RUCIFY = LoadUnit(2, 1)
  local3 = -1.467
  local4 = 0.0078
  local5 = 1.8687
  SetUnitPos(0, local3, local4, local5)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local3 - 0.25, local4, local5 + 0.25)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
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
  local1.BOSSa = LoadUnit(19, 108)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.BOSSa, local3 - 0.5, local4, local5 + 1.5)
  SetUnitDir(local1.BOSSa, 2)
  SetUnitScriptFile(local1.BOSSa, "/script/sub02/sub_0064c.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.8)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(local3, local4, local5 + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(60, -0.4, 0, 1.5, true)
  WaitMoveCamera()
  WaitTime(1.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCamera(40, 0.4, 0, -1.5, true)
  WaitMoveCamera()
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(5)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  UnloadUnit(local1.RUCIFY)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitFade()
end
