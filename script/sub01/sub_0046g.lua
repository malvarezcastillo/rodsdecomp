Fadeout(true, true, 0, 60)
WaitFade()
MoveUnit(0, 0, 0, 0, true)
DeleteAllEnemy()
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
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0046g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1083-1097
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(1, local1.UNITID)
  local1.MONK = LoadUnit(20, 39)
  local1.PREIST = LoadUnit(20, 6)
  SetUnitPos(0, 8.943887, 0.007812, -3.12373)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local3 + 0.25, local4, local5 + 0.3)
  SetUnitPos(local1.RUCIFY, local3 - 0.25, local4, local5 + 0.3)
  SetUnitPos(local1.MONK, local3 + 0.35, local4, local5 - 0.3)
  SetUnitPos(local1.PREIST, local3 + 0.5, local4, local5 - 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("登山客の男", "Male Climber　", "Male Climber　", local1.MONK)
  RegistTalkInfoL("登山客の女", "Woman Climber　", "Woman Climber　", local1.PREIST)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.HEROINE, 2)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.NIGHTINFO)
  SetCameraPos(local3 + 0.1, local4, local5 + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.PREIST, 1, 1)
  PlaySe(54)
  WaitTime(1.2)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(1.2)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  PlaySe(54)
  WaitTime(1.2)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(1.7)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitFrame(60)
  PlayBgm(6)
  OnGameFlag(856)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.MONK)
  UnloadUnit(local1.PREIST)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4001)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
