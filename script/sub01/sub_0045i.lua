Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1003-1059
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
  StopBgm(60)
  PlayBgm(8)
  SetFieldBgmNo(8)

  local function GetMidpoint(unit1, unit2) -- lines 1075-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  LoadMesData("s0045i.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, -9.4417, 0.0078, 5.4946)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitDir(0, 1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetEventMoveSpeedRate(0, 0.6)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local3 + 0.4, local4, local5 + 0.1)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.2)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(local1.WAIT_TENGO)
  local3, local4, local5 = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local3, local4, local5 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.RUCIFY, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.RUCIFY)
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 5, local1.EMOON_NORMAL)
  PlaySe(55)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  local1.PT1 = GetWorkValue(1)
  local1.PT2 = GetWorkValue(2)
  PartyOut(1)
  PartyOut(2)
  PartyIn(1, local1.PT1)
  PartyIn(2, local1.PT2)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(847)
  SetMainQuestID(36)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
