Fadeout(true, true, 0, 60)
WaitFade()
StopBgm(120)
WaitFrame(60)
PlayBgm(13)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1015-1019
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1023-1035
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1039-1045
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1049-1079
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

  local function JumpUnit(unit, height) -- lines 1083-1105
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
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
  local1.RUCIFY = LoadUnit(2, 2)
  local1.HEROINE = LoadUnit(1, 19, 0)
  local1.SOL = LoadUnit(20, 36)
  local1.GIRL = LoadUnit(20, 41)
  SetUnitAlpha(local1.SOL, 0, 0.1)
  SetUnitAlpha(local1.GIRL, 0, 0.1)
  local1.x, local1.y, local1.z = 0.65, 0.0078, 1.7
  SetUnitPos(0, local1.x - 1, local1.y, local1.z - 1)
  SetUnitPos(local1.RUCIFY, local1.x - 1 - 0.3, local1.y, local1.z - 1 - 0.1)
  SetUnitPos(local1.HEROINE, local1.x - 1 + 0.1, local1.y, local1.z - 1 - 0.4)
  SetUnitPos(local1.SOL, local1.x + 0, local1.y, local1.z + 0)
  SetUnitPos(local1.GIRL, local1.x + 0, local1.y, local1.z + 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.SOL)
  RegistTalkInfoL("子供", "Kid　", "Kid　", local1.GIRL, 80)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.SOL, 3)
  SetUnitDir(local1.GIRL, 3)
  LoadMesData("s0096e.msg")
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x - 0.1, local1.y, local1.z - 0.25 - 0.2)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(local1.SOL, 0.6)
  SetEventMoveSpeedRate(local1.GIRL, 0.8)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(55)
  WaitTime(0.5)
  SetMes(56)
  WaitTime(0.5)
  SetMes(57)
  WaitTime(0.5)
  MoveCamera(20, 0.15, 0, 0.15, true)
  WaitMoveCamera()
  PlaySe(50)
  WaitTime(0.8)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = 0.65, 0.0078, 1.7
  MoveCamera(30, local1.x - 0.35, local1.y, local1.z - 0.25 - 0.35)
  WaitMoveCamera()
  SetUnitAlpha(local1.SOL, 1, 0.5)
  MoveUnit(local1.SOL, -0.4, 0, -0.19999999999999998, true)
  WaitMoveUnit(local1.SOL)
  SetUnitAlpha(local1.GIRL, 1, 0.5)
  MoveUnit(local1.GIRL, -0.19999999999999998, 0, -0.4, true)
  SetMes(1)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = 0.050000000000000044, 0.0078, 1.0999999999999999
  MoveCamera(30, -0.15, 0, -0.15, true)
  MoveUnit(0, local1.x, local1.y, local1.z)
  MoveUnit(local1.RUCIFY, local1.x - 0.2, local1.y, local1.z + 0.2)
  MoveUnit(local1.HEROINE, local1.x + 0.2, local1.y, local1.z - 0.2)
  WaitMoveCamera()
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local1.GIRL, 2, 1, 80)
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
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  MoveCamera(60, 0.15, 0, 0.15, true)
  local1.x, local1.y, local1.z = 0.65, 0.0078, 1.7
  MoveUnit(local1.GIRL, local1.x, local1.y, local1.z)
  WaitMoveUnit(local1.GIRL)
  SetUnitAlpha(local1.GIRL, 0, 0.5)
  MoveUnit(local1.SOL, local1.x - 0.1, local1.y, local1.z - 0.1)
  WaitMoveUnit(local1.SOL)
  WaitTime(1.5)
  MoveUnit(local1.SOL, -0.11, 0, -0.11, true)
  WaitMoveUnit(local1.SOL)
  MoveCamera(60, -0.15, 0, -0.15, true)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  TurnToUnit(0, local1.RUCIFY)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.SOL)
  SetMes(23)
  WaitTime(0.5)
  SetBranch(0)
  TurnToUnit(0, local1.SOL)
  SetMes(24)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    TurnToUnit(0, local1.RUCIFY)
    SetMes(25)
    WaitTime(0.5)
    StartAutoEmotion(local1.SOL, 0, 1)
    PlaySe(41)
    WaitTime(1)
    SetMes(26)
    WaitTime(0.5)
    TurnToUnit(local1.RUCIFY, 0)
    SetMes(27)
    WaitTime(0.5)
    TurnToUnit(local1.RUCIFY, local1.SOL)
    TurnToUnit(0, local1.SOL)
    SetMes(28)
    WaitTime(0.5)
    SetMes(29)
    WaitTime(0.5)
    StartAutoEmotion(local1.SOL, 1, 1)
    PlaySe(54)
    WaitTime(1)
    SetMes(30)
    WaitTime(0.5)
    SetMes(31)
    WaitTime(0.5)
    StartAutoEmotion(local1.SOL, 0, 1)
    PlaySe(41)
    JumpUnit(local1.SOL, 0.4)
    WaitTime(1)
    SetMes(32)
    WaitTime(0.5)
    SetMes(33)
    WaitTime(0.5)
    StartAutoEmotion(local1.SOL, 5, 0.9)
    PlaySe(55)
    WaitTime(1)
    SetMes(34)
    WaitTime(0.5)
    StartAutoEmotion(0, 17, 1)
    PlaySe(53)
    WaitTime(1)
    SetMes(35)
    WaitTime(0.5)
    SetMes(36)
    WaitTime(0.5)
    TurnToUnit(0, local1.RUCIFY)
    SetMes(37)
    WaitTime(0.5)
    TurnToUnit(local1.RUCIFY, local1.HEROINE)
    SetMes(38)
    WaitTime(0.5)
    TurnToUnit(local1.HEROINE, local1.RUCIFY)
    StartAutoEmotion(local1.HEROINE, 1, 1)
    PlaySe(54)
    WaitTime(1)
    SetMes(39)
    WaitTime(0.5)
    SetMes(40)
    WaitTime(0.5)
    SetMes(41)
    WaitTime(0.5)
    TurnToUnit(0, local1.HEROINE)
    WaitTime(1)
    TurnToUnit(0, local1.RUCIFY)
    WaitTime(1)
    SetMes(42)
    WaitTime(0.5)
    StartAutoEmotion(0, 8, 1)
    PlaySe(41)
    WaitTime(1)
    OnGameFlag(1643)
    SetQuestID(96)
    SetQuestTown(5)
  else
    SetMes(43)
    WaitTime(0.5)
    SetMes(44)
    WaitTime(0.5)
    TurnToUnit(local1.RUCIFY, 0)
    SetMes(45)
    WaitTime(0.5)
    OnGameFlag(1645)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.SOL)
  UnloadUnit(local1.GIRL)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OnGameFlag(1642)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  StopBgm(120)
  WaitFrame(60)
  ChangeMap(5, 0, 0)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 5)
  Fadein(true, true, 60)
  WaitFade()
end
