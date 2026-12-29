do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 994-996
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local3(arg3, arg4, arg5, arg6) -- lines 999-1076
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(arg5)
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
    MoveCamera(arg6, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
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

  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(120)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, -9.2, 0.0078, -4.5)
  SetUnitPos(local1.VISERUK, -8.8, 0.0078, -5)
  SetUnitPos(local1.LICIRU, -9.5, 0.0078, -5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(0, 2)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(local1.LICIRU, 1)
  LoadMesData("d0814.msg")
  SetCameraToUnit(0)
  local3(0, local1.LICIRU, local1.VISERUK, 10)
  WaitTime(1)
  SetEventMoveSpeedRate(0, 0.8)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.LICIRU, 5)
  WaitTime(0.5)
  SetMes(0)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  MoveUnit(0, 0.2, 0, 0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(1)
  MoveUnit(0, -0.4, 0, 0, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(1)
  MoveUnit(0, 0.2, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(1)
  local3(0, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  MoveUnit(0, 0.3, 0, -2, true)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, 0.5, 0, -2, true)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, 0.1, 0, -2, true)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeMap(23, 0, 0)
  ChangeCameraDist(180)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0, 0.0078, -3)
  SetUnitPos(local1.VISERUK, 0, 0.0078, -3)
  SetUnitPos(local1.LICIRU, 0, 0.0078, -3)
  SetCameraToUnit(0)
  SetCameraPos(0, 0.0078, 1.4)
  WaitTime(0.5)
  Fadein(true, false, 30)
  WaitFade()
  MoveCamera(80, 0, 0.0078, -0.45)
  ChangeCameraDist(120, 80)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitPos(0, 0, 0.0078, -1.3)
  MoveUnit(0, 0, 0, 1.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitPos(local1.VISERUK, 0.1, 0.0078, -1.5)
  SetUnitPos(local1.LICIRU, -0.1, 0.0078, -1.5)
  MoveUnit(local1.VISERUK, 0.3, 0, 0.9, true)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -0.4, 0, 1.2, true)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(0.5)
  SetMes(3)
  MoveCameraToUnit(local1.VISERUK, 30)
  WaitMoveCamera()
  CharCameraMode(local1.VISERUK)
  MoveUnit(local1.VISERUK, -0.5, 0, 1.2, true)
  WaitMoveUnit(local1.VISERUK)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, -1.5, 0, -0.4, true)
  WaitMoveUnit(local1.VISERUK)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, 1, 0, 0.4, true)
  WaitMoveUnit(local1.VISERUK)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  StartEmotion(local1.VISERUK, 6)
  PlaySe(547)
  WaitTime(1)
  EndEmotion(local1.VISERUK)
  MoveUnit(local1.VISERUK, 0.2, 0, -0.2, true)
  WaitMoveUnit(local1.VISERUK)
  SetUnitDir(local1.LICIRU, 1)
  SetCameraToUnit(local1.VISERUK)
  SetUnitDir(0, 0)
  local3(0, local1.LICIRU, local1.VISERUK, 30)
  WaitMoveCamera()
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetMes(4)
  StartEmotion(0, 1)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(5)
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
  OffGameFlag(4000)
  PlacePartyNearHero()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
end
