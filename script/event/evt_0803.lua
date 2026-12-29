do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 994-996
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 999-1076
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1078-1081
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1083-1114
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

  local local6 = GetCameraDist()
  DispExtraCharacter(false)
  DeleteAllEnemy()
  ChangeCameraDist(120)
  OnGameFlag(4001)
  ChangeMap(22, 2, 0)
  DispExtraCharacter(false)
  OnGameFlag(4000)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 11, 0.0029, -11.7)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  LoadMesData("d0803.msg")
  CharCameraMode(0)
  WaitTime(1)
  Fadein(true, false, 60)
  MoveUnit(0, 0.3, 0, 1.8, true)
  WaitFade()
  WaitMoveUnit(0)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(0)
  SetUnitPos(local1.VISERUK, 11, 0.0029, -11.5)
  SetUnitDir(local1.VISERUK, 1)
  WaitTime(0.5)
  SetCameraToUnit(0)
  MoveCameraToUnit(local1.VISERUK, 40)
  WaitMoveCamera()
  CharCameraMode(local1.VISERUK)
  MoveUnit(local1.VISERUK, 0.1, 0, 1, true)
  WaitTime(1)
  SetUnitPos(local1.LICIRU, 11.5, 0.0029, -12)
  MoveUnit(local1.LICIRU, -0.1, 0, 1.5, true)
  SetMes(1)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 0)
  SetCameraToUnit(local1.VISERUK)
  MoveCameraToUnit(local1.LICIRU, 40)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 10)
  WaitTime(1.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  SetMes(2)
  SetUnitDir(0, 2)
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 40)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  MoveUnit(local1.LICIRU, -0.5, 0, 0.5, true)
  WaitMoveUnit(local1.LICIRU)
  MoveCameraToUnit(local1.LICIRU, 40)
  WaitTime(0.2)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.3)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  SetMes(4)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveCameraToUnit(local1.VISERUK, 40)
  WaitTime(0.2)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(0, 3)
  StartAutoEmotion(local1.VISERUK, 10, 1.5)
  WaitTime(0.5)
  SetMes(5)
  MoveCameraBetween3(0, local1.LICIRU, local1.VISERUK, 40)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(1)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  SetMes(6)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(7)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  OnGameFlag(58)
  OnGameFlag(59)
  OnGameFlag(60)
  OnGameFlag(61)
  OnGameFlag(62)
  OnGameFlag(63)
  OffGameFlag(4000)
  OffGameFlag(4001)
  CharCameraMode(0)
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  PlacePartyNearHero()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
end
