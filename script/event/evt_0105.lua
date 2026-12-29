Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 1007-1069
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

  local function GetMidpoint(unit1, unit2) -- lines 1077-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1095-1125
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1131-1135
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1139-1151
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1155-1161
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  UnitStatusRefresh(1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110, 1)
  WaitCameraDist()
  OnGameFlag(4000)
  LoadMesData("d0105.msg")
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.UNITHERO = LoadUnit(0, 0)
  local1.HEROINE = LoadUnit(20, 66)
  local1.PORING = LoadUnit(19, 76)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO, 80)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  EventCameraMode()
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.PORING, 1)
  SetUnitPos(local1.UNITHERO, -7.8, 0.0078, 1.5)
  SetUnitPos(local1.HEROINE, -7.28, 0.0078, 1.92)
  SetUnitPos(local1.PORING, -8, 0.0078, 1.1)
  SetCameraPos(-8, 0.0078, 1.05)
  SetUnitMotion(local1.PORING, 8)
  WaitUnitMotion(local1.PORING)
  SetUnitFixMotionFlag(local1.PORING, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  CharCameraMode(local1.UNITHERO)
  StopBgm(120)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(1.5)
  SetUnitMotion(local1.UNITHERO, 7)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.cnt = 12
  while local1.cnt > 0 do
    local1.x = local1.x + 0.00375
    local1.z = local1.z + 0.00375
    SetUnitPos(local1.UNITHERO, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UNITHERO, 9)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  PlayBgm(4, 0)
  SetBgmVolume(127, 120)
  WaitTime(1)
  SetCameraToUnit(local1.UNITHERO)
  StartAutoEmotion(local1.UNITHERO, 36, 1, 70)
  PlaySe(55)
  SetMes(0)
  WaitTime(0.5)
  ClearTalkInfoL("<HERO>", "<HERO>", "<HERO>")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  MoveCamera(60, -8, 0.0078, 1.1)
  WaitMoveCamera()
  SetUnitAlpha(local1.PORING, 0, 0.5)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.PORING)
  local1.eff = CreateEffect(local1.x, local1.y + 0.05, local1.z + 0.2, 2, 235)
  PlaySe(62)
  UnloadUnit(local1.PORING)
  WaitTime(1)
  SetUnitMotion(local1.UNITHERO, 1)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  StartEmotion(local1.UNITHERO, 0, 96, true)
  WaitTime(0.7)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.5)
  MoveUnit(local1.UNITHERO, -0.15, 0, -0.15, true)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 60)
  WaitFrame(30)
  SetUnitDir(local1.UNITHERO, 0)
  WaitFrame(60)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.eff = CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 0, 96, true)
  WaitTime(0.7)
  EndEmotion(local1.UNITHERO)
  WaitTime(1)
  PlaySe(4, 127)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  MoveCameraBetween(local1.UNITHERO, local1.HEROINE, 30)
  StartEmotion(local1.UNITHERO, 22)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  WaitMoveCamera()
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveUnit(local1.UNITHERO, local1.x - 0.2, local1.y, local1.z - 0.13)
  MoveCamera(30, local1.x - 0.1, local1.y, local1.z - 0.07 + -0.25)
  SetMes(5)
  WaitTime(0.5)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  local1.eff = CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.07, 2, 236)
  PlaySe(115, 60)
  WaitTime(1.5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 22)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  SetMes(9)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.7)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  MoveUnit(local1.UNITHERO, -0.15, 0, 0.6, true)
  MoveCamera(60, -0.08, 0, 0.3, true)
  WaitTime(0.7)
  TurnToUnit(local1.HEROINE, local1.UNITHERO)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.3)
  TurnToUnit(local1.UNITHERO, local1.HEROINE)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  MoveCamera(150, 0, 0, 0.5, true)
  MoveUnit(local1.UNITHERO, -0.45, 0, 1.8, true)
  StartAutoEmotion(local1.UNITHERO, 2, 1)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -0.2, 0, 0.8, true)
  WaitMoveUnit(local1.HEROINE)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 1)
  PlaySe(54)
  WaitTime(1)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -0.45, 0, 1.8, true)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitFrame(30)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  PlacePartyNearHero()
  SetUnitDir(0, 1)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.UNITHERO)
  AddItem(1, 38, 1)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OffGameFlag(4000)
  ClearTalkInfo()
  CharCameraMode(0)
  SetGameProgress(105)
  UnloadMesData()
  SetFieldBgmNo(4)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  SetMainQuestID(2)
  Fadein(true, true, 60)
  WaitFade()
end
