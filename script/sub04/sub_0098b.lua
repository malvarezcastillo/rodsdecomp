Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  if CheckGameFlag(422) == true then
    ChangeMap(5, 0, 0)
  end
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0098b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1023-1037
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1041-1071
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

  local function MoveCameraToUnit(unit, duration) -- lines 1075-1079
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1083-1095
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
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
  local1.UNITID = 7
  local1.VISERUK = LoadUnit(3, 5)
  local1.HEROINE = LoadUnit(1, 32)
  local1.BOY = LoadUnit(20, local1.UNITID)
  local2 = -0.347412
  local3 = 0.007812
  local4 = 0.628662
  SetUnitPos(0, local2, local3, local4)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.VISERUK, local2 + 0.9, local3, local4 + 0.8)
  SetUnitPos(local1.HEROINE, local2 - 0.2, local3, local4 - 0.2)
  SetUnitPos(local1.BOY, 0.473, local3, 1.505)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("青年", "Young Man　", "Young Man　", local1.BOY)
  TurnToUnit(0, local1.HEROINE)
  SetUnitDir(local1.VISERUK, 3)
  TurnToUnit(local1.HEROINE, 0)
  SetUnitDir(local1.BOY, 3)
  StartEmotion(0, 22)
  StartEmotion(local1.HEROINE, 22)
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
  ChangeCameraDist(120, 1)
  EventCameraMode()
  MoveCameraBetween(0, local1.HEROINE, 1)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  WaitTime(0.8)
  TurnToUnit(0, local1.BOY)
  StartAutoEmotion(0, 1, 1)
  StartAutoEmotion(local1.HEROINE, 1, 1)
  PlaySe(54)
  WaitTime(0.7)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(130)
  SetUnitDir(local1.BOY, 0)
  SetUnitPos(local1.BOY, local2 + 0.25, local3, local4)
  MoveCameraBetween(0, local1.BOY, 2)
  WaitMoveCamera()
  SetUnitDir(0, 6)
  WaitTime(1.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(1)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  MoveUnit(local1.VISERUK, -0.4, 0, -0.45, true)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetUnitDir(local1.BOY, 1)
  StartAutoEmotion(local1.BOY, 0, 1)
  PlaySe(41)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(1)
  local2, local3, local4 = GetMidpoint(local1.VISERUK, local1.BOY)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.VISERUK)
  MoveCamera(30, local2, local3, local4 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.VISERUK, 10, 1.5)
  WaitTime(1.1)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  TurnToUnit(0, local1.HEROINE)
  SetMes(18)
  WaitTime(0.5)
  OnGameFlag(1340)
  SetQuestID(98)
  SetQuestTown(5)
  TurnToUnit(0, local1.VISERUK)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1339)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.BOY)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  PlayBgm(9)
  ChangeMap(5, 0, 0)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  Fadein(true, true, 60)
  WaitFade()
end
