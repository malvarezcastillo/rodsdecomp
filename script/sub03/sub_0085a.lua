local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 10 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 10 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
if CheckGameFlag(1782) == true and CheckGameFlag(1784) == false then
  OffGameFlag(1781)
  OffGameFlag(1783)
  OffGameFlag(1785)
  OnGameFlag(1784)
end
if CheckGameFlag(1784) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 85 then
    ChangeScript("/script/sub03/sub_0085d.lbn")
    return
  elseif CheckGameFlag(1783) == true and CheckGameFlag(1781) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0085b.lbn")
    return
  elseif CheckGameFlag(1780) == true and CheckGameFlag(1781) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0085b.lbn")
    return
  elseif CheckGameFlag(1781) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0085d.lbn")
    return
  elseif CheckGameFlag(1785) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0085k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0085d.lbn")
      return
    end
  elseif CheckGameFlag(1780) == true and CheckGameFlag(1781) == true then
    ChangeScript("/script/sub03/sub_0085d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0085i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0085b.lbn")
    return
  end
elseif CheckGameFlag(1782) == true then
  ChangeScript("/script/sub03/sub_0085b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 85 then
  ChangeScript("/script/sub03/sub_0085d.lbn")
  return
elseif CheckGameFlag(1783) == true and CheckGameFlag(1781) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0085f.lbn")
  return
elseif CheckGameFlag(1780) == true and CheckGameFlag(1781) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0085f.lbn")
  return
elseif CheckGameFlag(1781) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0085d.lbn")
  return
elseif CheckGameFlag(1785) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0085c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0085d.lbn")
    return
  end
elseif CheckGameFlag(1780) == true and CheckGameFlag(1781) == true then
  ChangeScript("/script/sub03/sub_0085d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0085e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0085f.lbn")
  return
end
