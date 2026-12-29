local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.BossSummonPos = {}
MapInfo.BossSummonInfo = {}
MapInfo.Camera.X0 = 6.5
MapInfo.Camera.Z0 = 1.7
MapInfo.Camera.X1 = 12.5
MapInfo.Camera.Z1 = 10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2.5,
  Z0 = 1.6,
  X1 = 10,
  Y1 = 2,
  Z1 = 1.8,
  Action = 0,
  MapType = 35,
  MapNo = 3,
  PosNo = -1
}
if GetGameProgress() >= 105 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11.35,
    Y = 0.0078,
    Z = 8.75,
    Radius = 0.2,
    Action = 1,
    MapType = 13,
    MapNo = 2,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10.2788,
  Y = 0.0078,
  Z = 8.0029
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.6748,
  Y = 0.0078,
  Z = 2.9421
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0999,
  Y = 0.0078,
  Z = 4.6277
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.5222,
  Y = 0.0078,
  Z = 6.6479
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
if GetGameProgress() >= 415 then
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 9}
end
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 4
local1 = 1
MapInfo.BossSummonPos[local1] = {
  X = 8.26,
  Y = 0.0078,
  Z = 5.789
}
local1 = local1 + 1
MapInfo.BossSummonPos[local1] = {
  X = 8.26,
  Y = 0.0078,
  Z = 6.789
}
MapInfo.BossSummonPosNum = local1
local1 = 1
MapInfo.BossSummonInfo[local1] = {ID = 29}
MapInfo.BossSummonEnmNum = local1
MapInfo.BossSummonNum = 2
if GetGameProgress() == 104 and CheckGameFlag(79) == false then
  RegistFieldStartScript("/script/event/tut_100.lbn")
elseif GetGameProgress() == 414 then
  RegistFieldStartScript("/script/event/evt_0455.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if GetGameProgress() == 103 then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(4)
end
