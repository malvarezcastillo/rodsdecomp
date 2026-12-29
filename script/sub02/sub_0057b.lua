Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0057b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1037-1041
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1045-1057
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1059-1065
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1067-1097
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

  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  DispExtraCharacter(false)
  local1.UNITID = 55
  HideParty(0, true)
  local1.UNITHERO = LoadUnit(0, 0, 0)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  local1.SYOUNIN = LoadUnit(20, local1.UNITID)
  local2 = -0.247412
  local3 = 0.007812
  local4 = 0.228662
  SetUnitPos(local1.UNITHERO, local2, local3, local4)
  local2, local3, local4 = GetUnitPos(local1.UNITHERO)
  SetUnitPos(local1.VISERUK, local2 + 0.7, local3, local4 - 0.8)
  SetUnitPos(local1.LICIRU, local2 - 0.5, local3, local4 - 1.1)
  SetUnitPos(local1.SYOUNIN, local2 + 0.2, local3, local4 - 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.SYOUNIN)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.SYOUNIN, 0)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_NIGHTINFO = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(115)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(local1.UNITHERO, local1.SYOUNIN)
  SetCameraPos(local2, local3, local4 + -0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  ChangeCameraDist(130, 30)
  SetEventMoveSpeedRate(local1.VISERUK, 0.4)
  MoveUnit(local1.VISERUK, -0.3, 0, 0.7, true)
  StartAutoEmotion(local1.VISERUK, 1, 1.5)
  PlaySe(54)
  WaitTime(0.5)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  TurnToUnit(local1.SYOUNIN, local1.VISERUK)
  WaitTime(0.5)
  StartAutoEmotion(local1.SYOUNIN, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.8)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  TurnToUnit(local1.UNITHERO, local1.VISERUK)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.2)
  local2, local3, local4 = GetUnitPos(local1.VISERUK)
  MoveCamera(60, local2, local3, local4 + -0.25)
  ChangeCameraDist(110, 60)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.2)
  ChangeCameraDist(130, 40)
  local2, local3, local4 = GetMidpoint(local1.UNITHERO, local1.VISERUK)
  MoveCamera(40, local2, local3, local4 + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.2)
  local2, local3, local4 = GetUnitPos(local1.SYOUNIN)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartEmotion(local1.SYOUNIN, 22)
  WaitTime(0.5)
  SetMes(12)
  EndEmotion(local1.SYOUNIN)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.LICIRU)
  MoveCamera(40, local2 + 0.1, local3, local4 + 0.1 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.UNITHERO)
  MoveCamera(90, local2 - 0.2, local3, local4 - 0.2 + -0.25)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  MoveUnit(local1.LICIRU, local2 - 0.2, local3, local4 - 0.2)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 29, 1)
  WaitTime(1.5)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  OnGameFlag(1328)
  SetQuestID(-1)
  SetQuestTown(5)
  local2, local3, local4 = GetMidpoint(local1.UNITHERO, local1.SYOUNIN)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitTime(0.2)
  SetMes(14)
  WaitTime(0.5)
  MoveCameraToUnit(local1.SYOUNIN, 20)
  WaitMoveCamera()
  CharCameraMode(local1.SYOUNIN)
  MoveUnit(local1.SYOUNIN, 0.65, 0.072, 1.7)
  WaitMoveUnit(local1.SYOUNIN)
  SetCameraToUnit(local1.SYOUNIN)
  SetUnitAlpha(local1.SYOUNIN, 0, 1)
  WaitUnitAlpha(local1.SYOUNIN)
  MoveCameraBetween(local1.LICIRU, local1.VISERUK, 40)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(local1.UNITHERO, 2)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(local1.UNITHERO, local1.VISERUK)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  StartAutoEmotion(local1.UNITHERO, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(1)
  SetMes(18)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetQuestID(57)
  SetQuestTown(5)
  OnGameFlag(1327)
  OnGameFlag(1328)
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.SYOUNIN)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  SetFieldBgmNo(9)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  ChangeMap(5, 0, 0)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 5)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
