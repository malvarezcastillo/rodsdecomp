Fadeout(true, true, 0, 60)
SetBgmVolume(0, 90)
WaitTime(0.5)
DeleteAllEnemy()
WaitFade()
OnGameFlag(4000)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1013-1069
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

  local function GetMidpoint(unit1, unit2) -- lines 1075-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local4, local5, local6
  LoadMesData("s0064c.msg")
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OBK = LoadUnit(19, 21)
  local4 = -1.467
  local5 = 0.0078
  local6 = 1.8687
  SetUnitPos(0, local4, local5, local6)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local1.RUCIFY, local4 - 0.25, local5, local6 + 0.25)
  SetUnitPos(local1.OBK, local4 - 0.35, local5, local6 + 0.45)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.OBK, 2)
  SetUnitAlpha(local1.OBK, 0, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local4, local5, local6 = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(local4, local5, local6 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitTime(0.5)
  PlayBgm(13)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(1)
  PlaySe(32, 127)
  SetMes(2)
  WaitTime(0.5)
  AddMoney(10000)
  SetMes(3)
  WaitTime(1.5)
  SetUnitDir(local1.RUCIFY, 2)
  StartAutoEmotion(local1.RUCIFY, 19, 1)
  PlaySe(52)
  WaitTime(1.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  WaitTime(1)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 2, 1)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(0, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitAlpha(local1.OBK, 1, 1)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 25)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 0)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  StartEmotion(local1.OBK, 25, 60)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 1.5)
  StartAutoEmotion(local1.RUCIFY, 19, 1)
  PlaySe(52)
  MoveUnit(local1.RUCIFY, 1, 0, 0.1, true)
  WaitTime(0.5)
  EndEmotion(local1.OBK)
  SetUnitDir(0, 1)
  SetUnitDir(local1.OBK, 1)
  SetMes(15)
  WaitTime(1)
  SetUnitDir(0, 1)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(17)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  AddClearQuestCnt()
  AddGuildFame(100)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetQuestID(-1)
  SetQuestTown(-1)
  ClearTalkInfo()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.OBK)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  local local7 = 1
  if GetChrType(2) == 2 then
    local7 = 2
  end
  if GetTrustLv(local7) ~= 4 then
    SetTrustLv(local7, 4)
  end
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1335)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitTime(0.5)
  PlayBgm(4)
  SetFieldBgmNo(4)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
end
