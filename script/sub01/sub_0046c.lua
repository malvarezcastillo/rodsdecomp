SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
MoveUnit(0, 0, 0, 0, true)
WaitMoveUnit(0)
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0046c.msg")

  local function PlacePartyNearHero() -- lines 1025-1087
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

  local function GetMidpoint(unit1, unit2) -- lines 1091-1105
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(1, 1)
  SetUnitPos(0, 1.283887, 1.526812, -0.12573)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local2 + 0.4, local3, local4 + 0.2)
  SetUnitPos(local1.RUCIFY, local2 + 0.2, local3, local4 + 0.4)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  Fadein(true, false, 60)
  WaitFrame(30)
  PlayBgm(6)
  SetFieldBgmNo(6)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, 0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.7)
  SetMes(1)
  WaitTime(1)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1.2)
  SetMes(2)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 10, 1.5)
  WaitTime(1.7)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  local1.ITEM_TYPE = 0
  local1.INDEX = 13
  local1.NUM = 3
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(9)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
    OnGameFlag(857)
  else
    OnGameFlag(85)
    SetMes(8)
    WaitTime(0.5)
  end
  AddGuildFame(100)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(854)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  if CheckGameFlag(332) == true then
    ChangeScript("/script/event/famequest_subclear00.lbn")
    return
  elseif CheckGameFlag(334) == true then
    ChangeScript("/script/event/famequest_subclear01.lbn")
    return
  end
  Fadein(true, true, 60)
  WaitFade()
end
