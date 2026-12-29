OnGameFlag(4020)
ChangeMap(5, 0, 0)
OffGameFlag(4020)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 997-999
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1001-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1009-1012
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1014-1033
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  EventCameraMode()
  HideParty(0, true)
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
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  OnGameFlag(4000)
  LoadMesData("d0505.msg")
  local1.HEROINE = LoadUnit(1, 19, 0)
  local1.DK = LoadUnit(19, 81)
  if CheckGameFlag(2066) == true then
    local1.UHERO = LoadUnit(21, 0, 1, 1, 1)
  elseif CheckGameFlag(2067) == true then
    local1.UHERO = LoadUnit(21, 1, 1, 1, 1)
  elseif CheckGameFlag(2068) == true then
    local1.UHERO = LoadUnit(21, 2, 1, 1, 1)
  elseif CheckGameFlag(2069) == true then
    local1.UHERO = LoadUnit(21, 3, 1, 1, 1)
  elseif CheckGameFlag(2070) == true then
    local1.UHERO = LoadUnit(21, 4, 1, 1, 1)
  elseif CheckGameFlag(2071) == true then
    local1.UHERO = LoadUnit(21, 5, 1, 1, 1)
  elseif CheckGameFlag(2072) == true then
    local1.UHERO = LoadUnit(21, 6, 1, 1, 1)
  elseif CheckGameFlag(2073) == true then
    local1.UHERO = LoadUnit(21, 7, 1, 1, 1)
  elseif CheckGameFlag(2074) == true then
    local1.UHERO = LoadUnit(21, 8, 1, 1, 1)
  elseif CheckGameFlag(2075) == true then
    local1.UHERO = LoadUnit(21, 9, 1, 1, 1)
  elseif CheckGameFlag(2076) == true then
    local1.UHERO = LoadUnit(21, 10, 1, 1, 1)
  elseif CheckGameFlag(2077) == true then
    local1.UHERO = LoadUnit(21, 11, 1, 1, 1)
  elseif CheckGameFlag(2078) == true then
    local1.UHERO = LoadUnit(21, 12, 1, 1, 1)
  elseif CheckGameFlag(2079) == true then
    local1.UHERO = LoadUnit(21, 13, 1, 1, 1)
  elseif CheckGameFlag(2080) == true then
    local1.UHERO = LoadUnit(21, 14, 1, 1, 1)
  else
    local1.UHERO = LoadUnit(21, 0, 1, 1, 1)
  end
  if CheckGameFlag(2081) == true then
    local1.RUCIFY = LoadUnit(21, 1, 0, 5, 1)
  else
    local1.RUCIFY = LoadUnit(21, 8, 0, 5, 1)
  end
  if CheckGameFlag(2082) == true then
    local1.VISERUK = LoadUnit(21, 5, 17, 3, 1)
  else
    local1.VISERUK = LoadUnit(21, 12, 17, 3, 1)
  end
  if CheckGameFlag(2083) == true then
    local1.LICIRU = LoadUnit(21, 19, 28, 15, 1)
  else
    local1.LICIRU = LoadUnit(21, 26, 28, 15, 1)
  end
  SetUnitPos(local1.UHERO, -0.040527, 0.007812, -0.337891)
  SetUnitPos(local1.HEROINE, 0.058594, 0.007812, -0.708496)
  SetUnitPos(local1.DK, -0.800049, 0.005371, 0.550049)
  SetUnitPos(local1.RUCIFY, 0.452881, 0.007812, -0.008545)
  SetUnitPos(local1.LICIRU, -0.241455, 0.007812, -0.538574)
  SetUnitPos(local1.VISERUK, 0.387939, 0.007812, -0.718018)
  SetUnitDir(local1.UHERO, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.DK, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UHERO)
  RegistTalkInfoL("ダークナイト ", "Dark Knight　", "Dark Knight　", local1.DK)
  CharCameraMode(local1.DK)
  MoveCameraToUnit(local1.DK, 1)
  WaitFrame(1)
  Set2DEffect(true, 0)
  SetUnitMotion(local1.UHERO, 2)
  SetUnitFixMotionFlag(local1.UHERO, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(14)
  WaitTime(0.5)
  CharCameraMode(local1.DK)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  SetEventMoveSpeedRate(local1.DK, 0.2)
  MoveUnit(local1.DK, local1.x - 0.4, local1.y, local1.z + 0.4)
  SetMes(15)
  WaitTime(0.5)
  WaitMoveUnit(local1.DK)
  SetMes(39)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.DK, 0, 106, true)
  WaitTime(1)
  EndEmotion(local1.DK)
  SetCameraToUnit(local1.DK)
  ChangeCameraDist(120, 30)
  MoveCameraToUnit(local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.HEROINE, 15)
  WaitTime(0.5)
  WaitTime(0.2)
  MoveUnitBy(local1.HEROINE, 0.1, -0.15, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  ChangeCameraDist(130, 15)
  MoveCameraToUnit(local1.DK, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  SetMes(40)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UHERO, 10)
  SetMes(41)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  ClearTalkInfo()
  UnloadMesData()
  OffGameFlag(4000)
  Set2DEffect(false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  UnloadUnit(local1.UHERO)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.DK)
  DispExtraCharacter(true)
  HideParty(0, false)
  CharCameraMode(0)
  ChangeScript("/script/event/evt_0918.lbn")
  return
end
