OnGameFlag(4001)
DispExtraCharacter(true)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1017
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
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
      SetUnitDir(1, GetUnitDir(0))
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
      SetUnitDir(2, GetUnitDir(0))
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1020-1026
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1029-1044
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

  local function MoveCameraToUnit(unit, duration) -- lines 1047-1049
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1051-1057
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1059-1062
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  Set2DEffect(true, 0)
  DeleteAllEnemy()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  OnGameFlag(4000)
  LoadMesData("d0106.msg")
  ChangeMap(13, 3, 0)
  ChangeCameraDist(110, 1)
  WaitCameraDist()
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.HEROINE = LoadUnit(20, 66)
  local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  SetUnitAlpha(local1.UNITHERO, 1, 0.1)
  SetUnitAlpha(local1.HEROINE, 1, 0.1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.UNITHERO, 1)
  SetUnitPos(local1.UNITHERO, 7.48, 0.0078, -10.06)
  SetUnitPos(local1.HEROINE, 7.18, 0.0078, -10.36)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetMidpoint(local1.UNITHERO, local1.HEROINE)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetEventMoveSpeedRate(local1.HEROINE, 0.33)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.4)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(1)
  SetMes(18)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 15)
  StartAutoEmotion(local1.HEROINE, 0, 0.7, 96, true)
  SetMes(19)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 15, 96, false)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(local1.HEROINE, local1.UNITHERO, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 45)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 15, 96, false)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.5)
  CharCameraMode(local1.UNITHERO)
  SetEventMoveSpeedRate(local1.UNITHERO, 1)
  MoveUnit(local1.UNITHERO, -0.15, 0, -0.1, true)
  WaitMoveUnit(local1.UNITHERO)
  UnloadParts(local1.UNITHERO, 4)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetMes(23)
  WaitTime(0.5)
  SetCameraToUnit(local1.UNITHERO)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  WaitUnitMotion(local1.HEROINE)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(24)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  PlaySe(42)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  HideParty(0, false)
  OffGameFlag(4000)
  ChangeScript("/script/event/evt_0807.lbn")
  return
end
