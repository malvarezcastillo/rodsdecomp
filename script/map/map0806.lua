local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 10.85
MapInfo.Camera.Z0 = -17
MapInfo.Camera.X1 = 21
MapInfo.Camera.Z1 = -3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = -2,
  Z0 = -3.8,
  X1 = 20,
  Y1 = 2,
  Z1 = -3.6,
  Action = 0,
  MapType = 8,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10.8,
  Y0 = -2,
  Z0 = -17,
  X1 = 10.6,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 8,
  MapNo = 7,
  PosNo = -1
}
if CheckGameFlag(452) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 19.646,
    Y = 0.0078,
    Z = -10.1,
    Radius = 0.2,
    Action = 1,
    MapType = 12,
    MapNo = 2,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 15,
  Y = 0.2,
  Z = -8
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
  X = -10.158999999999999,
  Y = 0.0078,
  Z = 10.399999999999999
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 14.583,
  Y = 0.0078,
  Z = -15.0413
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 16.3232,
  Y = 0.0078,
  Z = -12.9861
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 15.7688,
  Y = 0.0078,
  Z = -9.5342
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 17.3438,
  Y = 0.0078,
  Z = -8.4968
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 13.4209,
  Y = 0.0078,
  Z = -7.2749
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 7}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 2
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
